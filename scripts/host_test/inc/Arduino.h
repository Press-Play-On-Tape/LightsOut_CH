#pragma once
// Host stand-in: Arduino.h for the game's headers.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t hostMicros;
inline uint32_t micros() { return hostMicros; }
