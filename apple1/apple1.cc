#include "apple1.h"

#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <array>
#include <cassert>

#include "third_party/incbin/incbin.h"

INCBIN(a1basic, "a1basic.bin");
INCBIN(wozmon, "wozmon.bin");

namespace ch65 {

std::array<uint8_t*, 65536 / Apple1::kDecoderSize> Apple1::make_decoder(
    std::span<uint8_t> ram, bool write) {
  std::array<uint8_t*, 65536 / Apple1::kDecoderSize> decoder = {};
  for (size_t i = 0; i < ram.size(); i += kDecoderSize) {
    decoder[i / kDecoderSize] = ram.data() + i;
  }
  if (!write) {
    decoder[0xFF00 / kDecoderSize] =
        const_cast<uint8_t*>(gwozmonData) - kDecoderSize + gwozmonSize;
    for (size_t i = 0; i < ga1basicSize; i += kDecoderSize) {
      decoder[(0xE000 + i) / kDecoderSize] =
          const_cast<uint8_t*>(ga1basicData) + i;
    }
  }
  decoder[0xD000 / kDecoderSize] = nullptr;
  return decoder;
}

uint8_t Apple1::io_read(uint16_t address) {
  // std::cerr << std::format("<- {:x}\n", address);
  switch (address) {
    case 0xd010:
      if (crA & 0x4) {
        int ch = ch_.value_or(0);
        ch_.reset();
        if (ch == 0x0A) {
          ch = 0x0D;
        }
        prA = ch | 0x80;
        return prA;
      } else {
        return ddrA;
      }
    case 0xd011:
      if (!ch_) {
        ch_ = console_->getch();
      }
      if (ch_) {
        crA |= 0x80;
      } else {
        crA &= 0x7f;
      }
      return crA;
    case 0xd012:
      if (crB & 0x4) {
        return prB;
      } else {
        return ddrB;
      }
    case 0xd013:
      return crB;
    default:
      return 0xFF;
  }
}

void Apple1::io_write(uint16_t address, uint8_t value) {
  // std::cerr << std::format("{:x} <- {:x}\n", address, value);

  switch (address) {
    case 0xd010:
      if (crA & 0x4) {
        prA = value;
      } else {
        ddrA = value;
      }
      break;
    case 0xd011:
      crA = value;
      break;
    case 0xd012:
      if (crB & 0x4) {
        prB = value & 0x7f;
        if (prB == '\r') {
          printf("\r\n");
        } else if (prB < ' ') {
          putchar('?');
        } else {
          putchar(prB);
        }
        fflush(stdout);
      } else {
        ddrB = value;
      }
      break;
    case 0xd013:
      crB = value;
      break;
  }
}

}  // namespace ch65
