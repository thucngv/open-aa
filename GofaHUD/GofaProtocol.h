#pragma once
#include <Arduino.h>
struct TrafficSignData {
    uint32_t position1=0, position2=0, distance2=0, position3=0, distance3=0;
    bool hasDistance2=false, hasDistance3=false;
};
struct SpeedData { uint32_t speed=0; };
struct SoundData { uint32_t soundId=0; };
struct OverspeedData { uint32_t overspeed=0, soundType=0; };
class GofaProtocol {
public:
    static bool parseTrafficSign(const uint8_t*, size_t, TrafficSignData&);
    // Provisional: speed field 1; sound field 1; overspeed fields 1 and 2.
    static bool parseSpeed(const uint8_t*, size_t, SpeedData&);
    static bool parseSound(const uint8_t*, size_t, SoundData&);
    static bool parseOverspeed(const uint8_t*, size_t, OverspeedData&);
    static void dumpProtobuf(const uint8_t*, size_t);
    static uint32_t speedLimitForSign(uint32_t);
    static const char* getSignName(uint32_t);
};
