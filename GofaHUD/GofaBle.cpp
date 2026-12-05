#include "GofaBle.h"
#include "GofaMirror.h"
#include "GofaProtocol.h"
#include <NimBLEDevice.h>
#include <freertos/queue.h>
#include <atomic>
#include <cstring>
namespace {
constexpr size_t MaxPacket=512;
// Serial logs keep only the start of each packet: printing a full 512-byte
// packet at 115200 baud would stall loop(), and with it the mirror.
constexpr size_t LogBytes=64;
constexpr uint32_t AdvertisingRetryMs=1000;
struct DebugEvent {
    uint16_t uuid=0, length=0, mtu=0;
    uint8_t kind=0; // 0 RX, 1 connected, 2 disconnected, 3 MTU
    bool valid=false;
    int reason=0;
    char address[24]={};
    uint8_t data[LogBytes]={};
};
QueueHandle_t debugQueue=nullptr;
std::atomic<uint32_t> dropped{0};
std::atomic<bool> restartAdvertising{false};
void queueDebug(const DebugEvent& e) {
    if(xQueueSend(debugQueue,&e,0)!=pdTRUE) ++dropped;
}
class ServerCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer*,NimBLEConnInfo& info) override {
        // GOFA may scan after OpenAA has attached to the same phone's BLE link.
        restartAdvertising=true;
        DebugEvent e; e.kind=1; e.mtu=info.getMTU();
        auto address=info.getAddress().toString();
        strncpy(e.address,address.c_str(),sizeof(e.address)-1); queueDebug(e);
    }
    void onDisconnect(NimBLEServer*,NimBLEConnInfo& info,int reason) override {
        GofaMirror::disconnected(info.getConnHandle());
        restartAdvertising=true;
        DebugEvent e; e.kind=2; e.reason=reason; queueDebug(e);
    }
    void onMTUChange(uint16_t mtu,NimBLEConnInfo&) override {
        DebugEvent e; e.kind=3; e.mtu=mtu; queueDebug(e);
    }
};
class WriteCallback : public NimBLECharacteristicCallbacks {
    uint16_t uuid;
public:
    explicit WriteCallback(uint16_t id):uuid(id) {}
    void onWrite(NimBLECharacteristic* chr,NimBLEConnInfo&) override {
        auto value=chr->getValue();
        const auto* data=reinterpret_cast<const uint8_t*>(value.data());
        size_t n=value.size();
        // Mirror the original bytes even if the provisional parser rejects them.
        GofaMirror::capture(uuid,data,n);
        // Parsing only validates packets for the Serial log; nothing else reads it.
        TrafficSignData t; SpeedData s; SoundData a; OverspeedData o;
        bool ok=false;
        switch(uuid) {
        case 0x3030:ok=GofaProtocol::parseTrafficSign(data,n,t);break;
        case 0x3031:ok=GofaProtocol::parseSpeed(data,n,s);break;
        case 0x3032:ok=GofaProtocol::parseSound(data,n,a);break;
        case 0x3033:ok=GofaProtocol::parseOverspeed(data,n,o);break;
        }
        DebugEvent e; e.uuid=uuid; e.valid=ok;
        e.length=uint16_t(n>MaxPacket?MaxPacket:n);
        const size_t logged=e.length<LogBytes?e.length:LogBytes;
        if(logged) memcpy(e.data,data,logged);
        queueDebug(e);
    }
};
ServerCallbacks serverCallbacks;
WriteCallback traffic(0x3030),speed(0x3031),sound(0x3032),overspeed(0x3033);
WriteCallback navigation(0x3038),timeSync(0x3039);
void printHex(const uint8_t* data,size_t length) {
    static const char digits[]="0123456789ABCDEF";
    char line[LogBytes*3+1];
    size_t p=0;
    for(size_t j=0;j<length;++j) {
        line[p++]=digits[data[j]>>4]; line[p++]=digits[data[j]&15]; line[p++]=' ';
    }
    line[p]=0;
    Serial.print(line);
}
}
void GofaBle::begin() {
    debugQueue=xQueueCreate(12,sizeof(DebugEvent));
    if(!debugQueue) { Serial.println("FATAL: debug queue allocation failed"); while(true) delay(1000); }
    NimBLEDevice::init("GOFA-HUD");
    // The peer negotiates the actual MTU; allow larger single-write messages.
    if(!NimBLEDevice::setMTU(517)) Serial.println("WARNING: preferred MTU not set");
    auto* server=NimBLEDevice::createServer();
    server->setCallbacks(&serverCallbacks,false);
    auto* info=server->createService("180A");
    info->createCharacteristic("2A24",NIMBLE_PROPERTY::READ)->setValue("EX1");
    info->createCharacteristic("2A26",NIMBLE_PROPERTY::READ)->setValue("G1.1.2");
    info->createCharacteristic("2A27",NIMBLE_PROPERTY::READ)->setValue("EX-REV1");
    const uint8_t error=0;
    info->createCharacteristic("2A3F",NIMBLE_PROPERTY::READ)->setValue(&error,1);
    auto* gofa=server->createService("2A60");
    const uint32_t props=NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR;
    gofa->createCharacteristic("3030",props,MaxPacket)->setCallbacks(&traffic);
    gofa->createCharacteristic("3031",props,MaxPacket)->setCallbacks(&speed);
    gofa->createCharacteristic("3032",props,MaxPacket)->setCallbacks(&sound);
    gofa->createCharacteristic("3033",props,MaxPacket)->setCallbacks(&overspeed);
    gofa->createCharacteristic("3038",props,MaxPacket)->setCallbacks(&navigation);
    gofa->createCharacteristic("3039",props,MaxPacket)->setCallbacks(&timeSync);
    GofaMirror::begin(server);
    auto* adv=NimBLEDevice::getAdvertising();
    // Test identification only; official 128-bit GOFA identification prefix is unknown.
    adv->setName("GOFA-HUD");
    adv->addServiceUUID("2A60");
    adv->enableScanResponse(true);
    Serial.printf("BLE address: %s\n",NimBLEDevice::getAddress().toString().c_str());
    Serial.println(adv->start()?"Advertising GOFA-HUD":"Advertising failed");
}
void GofaBle::loop() {
    GofaMirror::loop();
    // start() fails while every connection slot is taken; retry slowly, not every loop.
    static uint32_t advertisingRetryAt=0;
    if(int32_t(millis()-advertisingRetryAt)>=0 && restartAdvertising.exchange(false)) {
        if(!NimBLEDevice::getAdvertising()->start()) {
            restartAdvertising=true;
            advertisingRetryAt=millis()+AdvertisingRetryMs;
        }
    }
    const uint32_t lost=dropped.exchange(0);
    if(lost) Serial.printf("DEBUG queue full: %lu logs dropped\n",(unsigned long)lost);
    // Bound logging work per loop so the main task can yield regularly.
    DebugEvent e;
    for(unsigned k=0;k<2 && xQueueReceive(debugQueue,&e,0)==pdTRUE;++k) {
        if(e.kind==1) { Serial.printf("CONNECTED %s MTU=%u\n",e.address,e.mtu); continue; }
        if(e.kind==2) { Serial.printf("DISCONNECTED reason=%d\n",e.reason); continue; }
        if(e.kind==3) { Serial.printf("MTU=%u\n",e.mtu); continue; }
        const bool truncated=e.length>LogBytes;
        Serial.printf("RX %04X len=%u HEX: ",e.uuid,e.length);
        if(!e.length) Serial.print("(empty)");
        printHex(e.data,truncated?LogBytes:e.length);
        Serial.println(truncated?"...":"");
        if(truncated) Serial.println("PROTOBUF: not decoded (log truncated)");
        else GofaProtocol::dumpProtobuf(e.data,e.length);
        if(e.uuid==0x3038 || e.uuid==0x3039) {
            Serial.println("Raw capture only: protobuf schema not yet confirmed");
            continue;
        }
        Serial.println(e.valid?"Parse OK":"Parse FAILED");
        if(e.valid && e.uuid==0x3030 && !truncated) {
            TrafficSignData t;
            if(GofaProtocol::parseTrafficSign(e.data,e.length,t)) {
                Serial.printf("Signs: %s | %s | %s, limit=%lu\n",
                    GofaProtocol::getSignName(t.position1),GofaProtocol::getSignName(t.position2),
                    GofaProtocol::getSignName(t.position3),(unsigned long)GofaProtocol::speedLimitForSign(t.position1));
            }
        }
        if(e.uuid!=0x3030) Serial.println("Mapping PROVISIONAL: verify against GOFA packets");
    }
}
