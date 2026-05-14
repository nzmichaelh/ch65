/*
 * Copyright 2026 Michael Hope <michaelh@juju.nz>
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <array>

#include "console.h"
#include "cores/board.h"

namespace ch81 {

class Display {
 public:
  Display(Board* board, Console* console) : board_(board), console_(console) {}

  void draw();

 private:
  static constexpr uint16_t kDFile = 16396;
  static constexpr int kColumns = 32;
  static constexpr int kRows = 25;

  uint32_t get_changed();
  void skip_row(uint16_t& dfile, uint8_t*& p);
  void draw_row(uint16_t& dfile, uint8_t*& p);

  std::array<uint8_t, (kColumns + 1) * kRows> frame_;
  Board* board_;
  Console* console_;
};

}  // namespace ch81
