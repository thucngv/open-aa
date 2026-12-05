#include "GofaProtocol.h"
#include <stdint.h>
namespace {
bool varint(const uint8_t* d,size_t n,size_t& i,uint64_t& v) {
    v=0;
    for(unsigned k=0;k<10;++k) {
        if(i>=n) return false;
        uint8_t b=d[i++];
        if(k==9 && b>1) return false;
        v|=uint64_t(b&127)<<(7*k);
        if(!(b&128)) return true;
    }
    return false;
}
struct Field { uint32_t id; uint8_t wire; uint64_t value; size_t start, size; };
bool next(const uint8_t* d,size_t n,size_t& i,Field& f) {
    uint64_t tag=0;
    if(!varint(d,n,i,tag) || tag>UINT32_MAX || (tag>>3)==0) return false;
    f.id=tag>>3; f.wire=tag&7; f.value=0; f.size=0; f.start=i;
    if(f.wire==0) return varint(d,n,i,f.value);
    if(f.wire==1) f.size=8;
    else if(f.wire==5) f.size=4;
    else if(f.wire==2) {
        uint64_t len;
        if(!varint(d,n,i,len) || len>n-i) return false;
        f.start=i; f.size=size_t(len);
    } else return false; // Legacy groups deliberately unsupported.
    if(f.size>n-i) return false;
    i+=f.size;
    return true;
}
bool fields(const uint8_t* d,size_t n,uint32_t* v,bool* present,unsigned count) {
    size_t i=0;
    while(i<n) {
        Field f;
        if(!next(d,n,i,f)) return false;
        if(f.id<=count) {
            if(f.wire!=0 || f.value>UINT32_MAX) return false;
            v[f.id-1]=uint32_t(f.value); present[f.id-1]=true;
        }
    }
    return true;
}
}
bool GofaProtocol::parseTrafficSign(const uint8_t* d,size_t n,TrafficSignData& out) {
    uint32_t v[5]={}; bool p[5]={};
    if(!fields(d,n,v,p,5)) return false;
    TrafficSignData t;
    t.position1=v[0]; t.position2=v[1]; t.distance2=v[2];
    t.position3=v[3]; t.distance3=v[4];
    t.hasDistance2=p[2]; t.hasDistance3=p[4]; out=t; return true;
}
bool GofaProtocol::parseSpeed(const uint8_t* d,size_t n,SpeedData& out) {
    uint32_t v[1]={}; bool p[1]={};
    if(!fields(d,n,v,p,1)) return false;
    out.speed=v[0]; return true;
}
bool GofaProtocol::parseSound(const uint8_t* d,size_t n,SoundData& out) {
    uint32_t v[1]={}; bool p[1]={};
    if(!fields(d,n,v,p,1)) return false;
    out.soundId=v[0]; return true;
}
bool GofaProtocol::parseOverspeed(const uint8_t* d,size_t n,OverspeedData& out) {
    uint32_t v[2]={}; bool p[2]={};
    if(!fields(d,n,v,p,2)) return false;
    out.overspeed=v[0]; out.soundType=v[1]; return true;
}
void GofaProtocol::dumpProtobuf(const uint8_t* d,size_t n) {
    if(!n) Serial.println("PROTOBUF: empty/default message");
    size_t i=0;
    while(i<n) {
        Field f;
        if(!next(d,n,i,f)) { Serial.println("PROTOBUF: malformed or unsupported group"); return; }
        Serial.printf("field=%lu wire=%u ",(unsigned long)f.id,f.wire);
        if(f.wire==0) Serial.printf("value=%llu\n",(unsigned long long)f.value);
        else {
            Serial.printf("bytes=%u HEX: ",unsigned(f.size));
            for(size_t j=0;j<f.size;++j) Serial.printf("%02X ",d[f.start+j]);
            Serial.println();
        }
    }
}
uint32_t GofaProtocol::speedLimitForSign(uint32_t id) {
    if(id>=3 && id<=10) return id*10;
    return id==11 ? 120 : 0;
}
const char* GofaProtocol::getSignName(uint32_t id) {
    switch(id) {
    case 0:return "None";
    case 3:return "Limit 30"; case 4:return "Limit 40";
    case 5:return "Limit 50"; case 6:return "Limit 60";
    case 7:return "Limit 70"; case 8:return "Limit 80";
    case 9:return "Limit 90"; case 10:return "Limit 100";
    case 11:return "Limit 120";
    case 12:return "Enter residential"; case 13:return "Exit residential";
    case 14:return "No overtaking"; case 15:return "End no overtaking";
    case 17:return "Rest area"; case 18:return "Toll station";
    case 21:return "No left turn"; case 22:return "No right turn";
    case 23:return "No left / U-turn"; case 24:return "No right / U-turn";
    case 25:return "No left U-turn"; case 26:return "No right U-turn";
    case 27:return "No straight";
    case 32:return "Traffic camera"; case 33:return "Enforcement camera";
    case 34:return "Red light camera"; case 36:return "AI camera";
    default:return "Unknown";
    }
}
