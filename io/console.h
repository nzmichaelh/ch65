/*
 * Copyright 2026 Michael Hope <michaelh@juju.nz>
 * SPDX-License-Identifier: MIT
 */

#pragma once

// Console is a UTF-8 console that's controlled by ANSI escape codes.
#include <cstdint>
#include <optional>
#include <string_view>

namespace ch65 {

class Console {
 public:
  virtual ~Console() = default;

  // Returns the next input character, if any.
  virtual std::optional<uint8_t> getch() = 0;

  // Writes the next output character. Returns true if the character was
  // written.
  virtual bool putch(char16_t ch) = 0;

  virtual void puts(std::string_view str) = 0;
};

}  // namespace ch65
