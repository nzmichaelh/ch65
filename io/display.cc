// Copyright 2026 Michael Hope <michaelh@juju.nz>
// SPDX-License-Identifier: MIT

#include "display.h"

namespace ch81 {
namespace {

constexpr char16_t kCharacterSet[] = {
    ' ',     // SPACE
    0x2598,  // QUADRANT UPPER LEFT
    0x259D,  // QUADRANT UPPER RIGHT
    0x2580,  // UPPER HALF BLOCK
    0x2596,  // QUADRANT LOWER LEFT
    0x258C,  // LEFT HALF BLOCK
    0x259E,  // QUADRANT UPPER RIGHT AND LOWER LEFT
    0x259B,  // QUADRANT UPPER LEFT AND UPPER RIGHT AND LOWER LEFT
    0x2592,  // MEDIUM SHADE
    0,       // U+1FB8F LOWER HALF MEDIUM SHADE (special cased)
    0,       // U+1FB8E UPPER HALF MEDIUM SHADE (special cased)
    '"',     // QUOTATION MARK
    0x00A3,  // POUND SIGN
    '$',     // DOLLAR SIGN
    ':',     // COLON
    '?',     // QUESTION MARK

    '(',  // LEFT PARENTHESIS
    ')',  // RIGHT PARENTHESIS
    '>',  // GREATER-THAN SIGN
    '<',  // LESS-THAN SIGN
    '=',  // EQUALS SIGN
    '+',  // PLUS SIGN
    '-',  // HYPHEN-MINUS
    '*',  // ASTERISK
    '/',  // SOLIDUS
    ';',  // SEMICOLON
    ',',  // COMMA
    '.',  // FULL STOP
    '0',  // DIGIT ZERO
    '1',  // DIGIT ONE
    '2',  // DIGIT TWO
    '3',  // DIGIT THREE

    '4',  // DIGIT FOUR
    '5',  // DIGIT FIVE
    '6',  // DIGIT SIX
    '7',  // DIGIT SEVEN
    '8',  // DIGIT EIGHT
    '9',  // DIGIT NINE

    'A',    'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
    'N',    'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
};

constexpr uint8_t kHalt = 118;

}  // namespace

uint32_t Display::get_changed() {
  uint16_t dfile = board_->read16(kDFile);
  uint32_t changed = 0;
  auto p = frame_.begin();
  for (int y = 0; y < kRows; ++y) {
    for (uint8_t ch = board_->read(dfile++);; ch = board_->read(dfile++)) {
      if (ch != *p++) {
        changed |= 1U << y;
      }
      if (ch == kHalt) {
        break;
      }
    }
  }
  return changed;
}

void Display::skip_row(uint16_t& dfile, uint8_t*& p) {
  for (uint8_t ch = board_->read(dfile++);; ch = board_->read(dfile++)) {
    *p++ = ch;
    if (ch == kHalt) {
      console_->puts("\r\n");
      return;
    }
  }
}

void Display::draw_row(uint16_t& dfile, uint8_t*& p) {
  for (uint8_t ch = board_->read(dfile++);; ch = board_->read(dfile++)) {
    *p++ = ch;
    if (ch == kHalt) {
      console_->puts(
          "\x1b[K"  // Clear to end of line
          "\r\n");
      return;
    }
    bool invert = (ch >= 128);
    ch %= 128;
    if (invert) {
      console_->puts("\x1b[7m");
    }
    if (ch == 9) {
      console_->puts("\U0001FB8F");
    } else if (ch == 10) {
      console_->puts("\U0001FB8E");
    } else if (ch >= std::size(kCharacterSet)) {
      console_->puts("?");
    } else {
      console_->putch(kCharacterSet[ch]);
    }
    if (invert) {
      console_->puts("\x1b[27m");
    }
  }
}

void Display::draw() {
  uint32_t changed = get_changed();
  if (changed == 0) {
    return;
  }
  uint16_t dfile = board_->read16(kDFile);
  console_->puts(
      "\x1b[?25l"  // Hide the cursor
      "\x1b[;H"    // Home
  );
  auto p = frame_.begin();
  for (int y = 0; y < kRows; ++y) {
    if ((changed & (1U << y)) == 0) {
      skip_row(dfile, p);
    } else {
      draw_row(dfile, p);
    }
  }
  console_->puts(
      "\x1b[K\n\x1b[K"
      "\x1b[?25h"  // Show the cursor
      "\r\n");
}

}  // namespace ch81
