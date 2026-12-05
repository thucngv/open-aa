#pragma once
#include <NimBLEDevice.h>
namespace GofaMirror {
void begin(NimBLEServer* server);
void capture(uint16_t uuid,const uint8_t* data,size_t length);
void disconnected(uint16_t handle);
void loop();
}
