// Copyright 2026 Michael Hope <michaelh@juju.nz>
// SPDX-License-Identifier: MIT

#include "apple1.h"

#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#include <array>
#include <cassert>

#include "third_party/incbin/incbin.h"

INCBIN(rom, "rom.bin");

namespace ch65 {

std::array<uint8_t*, 65536 / Apple1::kDecoderSize> Apple1::make_decoder(
    std::span<uint8_t> ram, bool write) {
  std::array<uint8_t*, 65536 / Apple1::kDecoderSize> decoder = {};
  for (size_t i = 0; i < ram.size(); i += kDecoderSize) {
    decoder[i / kDecoderSize] = ram.data() + i;
  }
  if (!write) {
    for (size_t i = 0; i < gromSize; i += kDecoderSize) {
      decoder[(0xE000 + i) / kDecoderSize] = const_cast<uint8_t*>(gromData) + i;
    }
  }
  decoder[0xD000 / kDecoderSize] = nullptr;
  return decoder;
}

const uint8_t* Apple1::make_rom() { return gromData - kBasicStart; }

uint8_t Apple1::read_slow(uint16_t address) {
  if (const uint8_t* p = map(address); p != nullptr) {
    return *p;
  } else {
    return io_read(address);
  }
}

void Apple1::write_slow(uint16_t address, uint8_t value) {
  if (uint8_t* page = write_decoder_[address / kDecoderSize]; page != nullptr) {
    page[address % kDecoderSize] = value;
  } else {
    io_write(address, value);
  }
}

uint8_t Apple1::io_read(uint16_t address) {
  // std::cerr << std::format("<- {:x}\n", address);
  switch (address) {
    case 0xd010:
      if (cr_a_ & 0x4) {
        int ch = ch_.value_or(0);
        ch_.reset();
        if (ch == 0x0A) {
          ch = 0x0D;
        }
        pr_a_ = ch | 0x80;
        return pr_a_;
      } else {
        return ddr_a_;
      }
    case 0xd011:
      if (!ch_) {
        ch_ = console_->getch();
      }
      if (ch_) {
        cr_a_ |= 0x80;
      } else {
        cr_a_ &= 0x7f;
      }
      return cr_a_;
    case 0xd012:
      if (cr_b_ & 0x4) {
        return pr_b_;
      } else {
        return ddr_b_;
      }
    case 0xd013:
      return cr_b_;
    default:
      return 0xFF;
  }
}

void Apple1::io_write(uint16_t address, uint8_t value) {
  // std::cerr << std::format("{:x} <- {:x}\n", address, value);

  switch (address) {
    case 0xd010:
      if (cr_a_ & 0x4) {
        pr_a_ = value;
      } else {
        ddr_a_ = value;
      }
      break;
    case 0xd011:
      cr_a_ = value;
      break;
    case 0xd012:
      if (cr_b_ & 0x4) {
        pr_b_ = value & 0x7f;
        if (pr_b_ == '\r') {
          printf("\r\n");
        } else if (pr_b_ < ' ') {
          putchar('?');
        } else {
          putchar(pr_b_);
        }
        fflush(stdout);
      } else {
        ddr_b_ = value;
      }
      break;
    case 0xd013:
      cr_b_ = value;
      break;
  }
}

}  // namespace ch65
