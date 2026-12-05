#include "GofaMirror.h"
#include <Arduino.h>
#include <algorithm>
#include <atomic>
#include <cstring>
namespace {
constexpr uint16_t NoPeer=0xffff;
constexpr size_t MaxPacket=512, Header=10, Chunk=10;
// 20-byte notifications work even with the default ATT MTU of 23.
struct Packet { uint32_t seq,epoch; uint16_t length; uint8_t channel,data[MaxPacket]; };
// OpenAA reads only traffic signs (0x3030) and speed (0x3031). GOFA sends whole
// replacement messages, so each channel keeps only its newest packet: a slow
// mirror never delays a fresh speed update behind stale or unrelated data.
constexpr uint16_t Channels[]={0x3030,0x3031};
constexpr size_t SlotCount=sizeof(Channels)/sizeof(Channels[0]);
struct Slot { Packet packet; bool pending; };
Slot slots[SlotCount];
portMUX_TYPE slotMux=portMUX_INITIALIZER_UNLOCKED;
NimBLECharacteristic* output=nullptr;
std::atomic<uint16_t> peer{NoPeer};
std::atomic<uint32_t> epoch{0},sequence{0},dropped{0},replaced{0};
class Subscriber : public NimBLECharacteristicCallbacks {
    void onSubscribe(NimBLECharacteristic*,NimBLEConnInfo& info,uint16_t value) override {
        // This PoC supports one receiving phone. GOFA never subscribes here.
        if(value&1) {
            peer=NoPeer; ++epoch; peer=info.getConnHandle();
        } else if(peer==info.getConnHandle()) { peer=NoPeer; ++epoch; }
    }
} subscriber;
void le16(uint8_t* b,uint16_t v) { b[0]=v; b[1]=v>>8; }
int slotFor(uint16_t uuid) {
    for(size_t i=0;i<SlotCount;++i) if(Channels[i]==uuid) return int(i);
    return -1;
}
// Oldest pending packet first, so the two channels keep their arrival order.
bool takeNext(Packet& out) {
    bool found=false;
    portENTER_CRITICAL(&slotMux);
    int best=-1;
    for(size_t i=0;i<SlotCount;++i) {
        if(!slots[i].pending) continue;
        if(best<0 || int32_t(slots[i].packet.seq-slots[best].packet.seq)<0) best=int(i);
    }
    if(best>=0) { out=slots[best].packet; slots[best].pending=false; found=true; }
    portEXIT_CRITICAL(&slotMux);
    return found;
}
}
void GofaMirror::begin(NimBLEServer* server) {
    auto* service=server->createService("b7a10001-6b4d-4c8f-9a21-8f026e4d9100");
    output=service->createCharacteristic("b7a10002-6b4d-4c8f-9a21-8f026e4d9100",NIMBLE_PROPERTY::NOTIFY,20);
    output->setCallbacks(&subscriber);
}
void GofaMirror::capture(uint16_t uuid,const uint8_t* data,size_t length) {
    const int slot=slotFor(uuid);
    if(slot<0) return;
    const uint32_t seq=++sequence;
    if(peer==NoPeer) return;
    if(length>MaxPacket) { ++dropped; return; }
    const uint32_t currentEpoch=epoch.load();
    portENTER_CRITICAL(&slotMux);
    Slot& s=slots[slot];
    if(s.pending) ++replaced;
    s.packet.seq=seq; s.packet.epoch=currentEpoch; s.packet.channel=uint8_t(uuid);
    s.packet.length=uint16_t(length);
    if(length) memcpy(s.packet.data,data,length);
    s.pending=true;
    portEXIT_CRITICAL(&slotMux);
}
void GofaMirror::disconnected(uint16_t handle) {
    if(peer==handle) { peer=NoPeer; ++epoch; }
}
void GofaMirror::loop() {
    static Packet packet{};
    static bool active=false;
    static uint16_t offset=0;
    static uint8_t failures=0;
    static uint32_t sentAt=0;
    const uint32_t lost=dropped.exchange(0);
    if(lost) Serial.printf("MIRROR: %lu packets dropped\n",(unsigned long)lost);
    const uint32_t superseded=replaced.exchange(0);
    if(superseded) Serial.printf("MIRROR: %lu unsent packets replaced by newer data\n",(unsigned long)superseded);
    if(uint32_t(millis()-sentAt)<5) return;
    if(!active) {
        if(!takeNext(packet)) return;
        active=true; offset=0; failures=0;
    }
    const auto target=peer.load();
    if(target==NoPeer || packet.epoch!=epoch.load()) { active=false; return; }
    uint8_t frame[Header+Chunk]={1,packet.channel};
    for(unsigned i=0;i<4;++i) frame[2+i]=packet.seq>>(8*i);
    le16(frame+6,packet.length); le16(frame+8,offset);
    const size_t count=std::min(Chunk,size_t(packet.length-offset));
    if(count) memcpy(frame+Header,packet.data+offset,count);
    sentAt=millis();
    if(!output->notify(frame,Header+count,target)) {
        if(++failures>=3) { ++dropped; active=false; }
        return;
    }
    failures=0; offset+=count;
    if(offset==packet.length) active=false;
}
