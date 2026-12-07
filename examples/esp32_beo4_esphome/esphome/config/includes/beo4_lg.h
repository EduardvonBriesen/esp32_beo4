#pragma once

#include <cstdint>

#include "beo4.h"

// LG NEC command bytes, as documented in LG's IR code table. A negative value
// means that this Beo4 source/command has no LG IR equivalent here.
inline int16_t beo4_to_lg_command(uint8_t source, uint8_t command) {
  if (source == BEO_SRC_ALL && command == BEO_CMD_STANDBY) {
    return 0xC5;  // Discrete power off (supported by many LG TVs).
  }
  if (source != BEO_SRC_VIDEO) {
    return -1;
  }
  if (command <= BEO_CMD_NUM_9) {
    return 0x10 + command;
  }
  switch (command) {
    case BEO_CMD_TV:           return 0xC4;  // Discrete power on.
    case BEO_CMD_STANDBY:      return 0xC5;  // Discrete power off.
    case BEO_CMD_VOL_UP:       return 0x02;
    case BEO_CMD_VOL_DOWN:     return 0x03;
    case BEO_CMD_MUTE:
    case BEO_CMD_STOP:         return 0x09;
    case BEO_CMD_UP:
    case BEO_CMD_UP_REPEAT:    return 0x40;
    case BEO_CMD_DOWN:
    case BEO_CMD_DOWN_REPEAT:  return 0x41;
    case BEO_CMD_LEFT:
    case BEO_CMD_LEFT_REPEAT:  return 0x07;
    case BEO_CMD_RIGHT:
    case BEO_CMD_RIGHT_REPEAT: return 0x06;
    case BEO_CMD_GO:
    case BEO_CMD_GO_REPEAT:    return 0x44;
    case BEO_CMD_RETURN:
    case BEO_CMD_RED:          return 0x28;  // Back.
    case BEO_CMD_BLUE:         return 0x7C;  // Home.
    case BEO_CMD_EXIT:         return 0x5B;
    case BEO_CMD_MENU:         return 0x43;  // Settings.
    default:                   return -1;
  }
}

// Do not repeat one-shot operations such as power, mute, or digit entry.
inline bool beo4_lg_repeatable(uint8_t command) {
  switch (command) {
    case BEO_CMD_VOL_UP:
    case BEO_CMD_VOL_DOWN:
    case BEO_CMD_UP:
    case BEO_CMD_UP_REPEAT:
    case BEO_CMD_DOWN:
    case BEO_CMD_DOWN_REPEAT:
    case BEO_CMD_LEFT:
    case BEO_CMD_LEFT_REPEAT:
    case BEO_CMD_RIGHT:
    case BEO_CMD_RIGHT_REPEAT:
      return true;
    default:
      return false;
  }
}
