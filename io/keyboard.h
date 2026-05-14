/*
 * Copyright 2026 Michael Hope <michaelh@juju.nz>
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <array>
#include <cstdint>
#include <optional>

namespace ch81 {

class Keyboard {
 public:
  Keyboard();

  // Feeds a character from the console into the keyboard emulator.
  void feed(int ch);

  // Advances the state of the keyboard. After enough ticks have passed, keys
  // may come up.
  void tick();

  // Returns the bitmask of keys for the row `row`.
  uint8_t get_row(int row) { return rows_[row]; }

 private:
  enum class State : int8_t {
    kIdle,
    kChord,
    kEscape,
    kBracket,
  };

  void down(int ch, bool shift = false);

  std::array<uint8_t, 8> rows_;

  State state_ = State::kIdle;
  std::optional<uint8_t> ch_;
  int8_t scans_ = 0;
  std::optional<int8_t> down_at_;
};

}  // namespace ch81
