#pragma once
#include <Settings.h>
#define uselessMachineMosfet 4
#define uselessMachineReleaseReadyLED 3

#define delayDialWiperPin A2
#define delayPotentMosfet 2

#define solenoidMosfet 9
#define speakerHigh 8
#define speakerMosfet 7

namespace EGR101Lib{
    int readDelayConfig();
}