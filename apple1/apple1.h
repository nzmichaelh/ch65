/*
 * Copyright 2026 Michael Hope <michaelh@juju.nz>
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <span>

#include "io/console.h"

namespace ch65 {

class Apple1 {
 public:
  Apple1(Console* console) : console_(console) {}

  // Implements `Board`.
  [[nodiscard]] uint8_t* map(uint16_t address) {
    if (uint8_t* page = decoder_[address / kDecoderSize]; page != nullptr) {
      return &page[address % kDecoderSize];
    }
    return nullptr;
  }

  [[nodiscard]] uint8_t read(uint16_t address) {
    if (address < kDecoderSize) {
      return ram_[address];
    } else {
      return read_slow(address);
    }
  }

  [[nodiscard]] uint16_t read16(uint16_t address) {
    return read(address) | (read(address + 1) << 8);
  }

  void write(uint16_t address, uint8_t value) {
    if (address < kDecoderSize) {
      ram_[address] = value;
    } else {
      write_slow(address, value);
    }
  }

  void write16(uint16_t address, uint16_t value) {
    write(address, value & 0xFF);
    write(address + 1, value >> 8);
  }

  [[nodiscard]] uint8_t fetch(uint16_t address) {
    if (address >= kBasicStart) {
      return rom_[address];
    } else {
      return read_slow(address);
    }
  }

 private:
  static constexpr int kBasicStart = 0xE000;
  static constexpr int kRamSize = 4096;
  static constexpr int kDecoderSize = std::min<int>(kRamSize, 4096);

  uint8_t io_read(uint16_t address);
  void io_write(uint16_t address, uint8_t value);
  uint8_t read_slow(uint16_t address);
  void write_slow(uint16_t address, uint8_t value);

  static std::array<uint8_t*, 65536 / kDecoderSize> make_decoder(
      std::span<uint8_t> ram, bool write);
  static const uint8_t* make_rom();

  const std::array<uint8_t*, 65536 / kDecoderSize> decoder_ =
      make_decoder(ram_, false);

  const std::array<uint8_t*, 65536 / kDecoderSize> write_decoder_ =
      make_decoder(ram_, true);

  const uint8_t* rom_ = make_rom();
  std::array<uint8_t, kRamSize> ram_ = {};

  uint8_t cr_a_ = 0xA7;
  uint8_t pr_a_ = 0;
  uint8_t ddr_a_ = 0;

  uint8_t cr_b_ = 0xA7;
  uint8_t pr_b_ = 0;
  uint8_t ddr_b_ = 0;

  Console* console_;
  std::optional<uint8_t> ch_;
};

}  // namespace ch65
