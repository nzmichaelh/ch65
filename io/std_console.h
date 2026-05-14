/*
 * Copyright 2026 Michael Hope <michaelh@juju.nz>
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstdint>
#include <iostream>
#include <optional>

#include "io/console.h"
#include "third_party/linux_conio/linux_conio.h"

namespace ch65 {

class StdConsole final : public Console {
 public:
  ~StdConsole() override { disable_conio_mode(); }

  std::optional<uint8_t> getch() override {
    if (!conio_mode_) {
      enable_conio_mode();
      conio_mode_ = true;
    }
    if (_kbhit()) {
      return _getch();
    }
    return std::nullopt;
  }

  bool putch(char16_t ch) override {
    if (ch < 0x80) {
      out.put(static_cast<char>(ch));
    } else if (ch < 0x800) {
      out.put(static_cast<char>(0xC0 | (ch >> 6)));
      out.put(static_cast<char>(0x80 | (ch & 0x3F)));
    } else {
      out.put(static_cast<char>(0xE0 | (ch >> 12)));
      out.put(static_cast<char>(0x80 | ((ch >> 6) & 0x3F)));
      out.put(static_cast<char>(0x80 | (ch & 0x3F)));
    }
    return true;
  }

  void puts(std::string_view str) override { out << str; }

  std::ostream& out = std::cout;
  std::ostream& err = std::cerr;

 private:
  bool conio_mode_ = false;
};

}  // namespace ch65
