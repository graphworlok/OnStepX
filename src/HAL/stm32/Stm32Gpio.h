// STM32duino core 3.x adopts the ArduinoCore-API, whose native GPIO API uses PinMode/PinStatus enums.
// Shared drivers pass modes and output levels held in integer configuration fields.
#pragma once

#include <Arduino.h>

// The core supplies integer overloads in namespace arduino (api/Compat.h). Import them so
// shared drivers' explicitly qualified ::pinMode/::digitalWrite calls work too.
// Older (2.x) cores take plain integers and need nothing here.
#ifdef __COMPAT_H__
using arduino::pinMode;
using arduino::digitalWrite;
#endif
