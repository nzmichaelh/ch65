// Copyright 2026 Michael Hope <michaelh@juju.nz>
// SPDX-License-Identifier: MIT

#include "keyboard.h"

namespace ch81 {
namespace {

// Keycode maps a single character to the row and column on the keyboard.
struct Keycode {
  char ch;
  uint8_t row;
  uint8_t column;
  bool shift;
};

constexpr std::initializer_list<Keycode> kKeycodes = {
    {'z', 0, 2},
    {'x', 0, 4},
    {'c', 0, 8},
    {'v', 0, 16},
    {'a', 1, 1},
    {'s', 1, 2},
    {'d', 1, 4},
    {'f', 1, 8},
    {'g', 1, 16},
    {'q', 2, 1},
    {'w', 2, 2},
    {'e', 2, 4},
    {'r', 2, 8},
    {'t', 2, 16},
    {'1', 3, 1},
    {'2', 3, 2},
    {'3', 3, 4},
    {'4', 3, 8},
    {'5', 3, 16},
    {'0', 4, 1},
    {'9', 4, 2},
    {'8', 4, 4},
    {'7', 4, 8},
    {'6', 4, 16},
    {'p', 5, 1},
    {'o', 5, 2},
    {'i', 5, 4},
    {'u', 5, 8},
    {'y', 5, 16},
    {'\n', 6, 1},
    {'l', 6, 2},
    {'k', 6, 4},
    {'j', 6, 8},
    {'h', 6, 16},
    {' ', 7, 1},
    {'.', 7, 2},
    {'m', 7, 4},
    {'n', 7, 8},
    {'b', 7, 16},

    // Alternates
    {'\r', 6, 1},
};

constexpr std::initializer_list<std::pair<char, char>> kChorded = {
    {'\x7f', '0'},
    {'$', 'u'},
    {'(', 'i'},
    {')', 'o'},
    {'"', 'p'},
    {'-', 'j'},
    {'+', 'k'},
    {'=', 'l'},
    {':', 'z'},
    {';', 'x'},
    {'?', 'c'},
    {'/', 'v'},
    {'*', 'b'},
    {'<', 'n'},
    {'>', 'm'},
    {',', '.'},
    // Arrows
    {'A', '7'},
    {'B', '6'},
    {'C', '8'},
    {'D', '5'},
};

constexpr uint8_t kChordBit = 0x80;
constexpr uint8_t kAllKeysUp = 0xFF;
constexpr int kHoldTicks = 5;
constexpr int kReleaseTicks = 14;
constexpr uint8_t kShiftColumn = 1;

constexpr std::array<Keycode, 128> kKeyMap = [] {
  std::array<Keycode, 128> map = {};
  for (const Keycode& keycode : kKeycodes) {
    map[keycode.ch] = keycode;
  }
  for (auto [ch, root] : kChorded) {
    Keycode base = map[root];
    base.shift = true;
    map[ch] = base;
  }
  return map;
}();

}  // namespace

Keyboard::Keyboard() { std::fill(rows_.begin(), rows_.end(), kAllKeysUp); }

void Keyboard::feed(int ch) {
  switch (state_) {
    case State::kIdle:
      if (ch == '\x1b') {
        state_ = State::kEscape;
      } else if (ch == '\\') {
        state_ = State::kChord;
      } else {
        ch_ = ch;
      }
      break;
    case State::kChord:
      ch_ = ch | kChordBit;
      state_ = State::kIdle;
      break;
    case State::kEscape:
      if (ch == '[') {
        state_ = State::kBracket;
      } else {
        ch_ = ch;
        state_ = State::kIdle;
      }
      break;
    case State::kBracket:
      ch_ = ch | kChordBit;
      state_ = State::kIdle;
      break;
  }
}

void Keyboard::tick() {
  ++scans_;
  if (down_at_.has_value()) {
    int8_t elapsed = scans_ - *down_at_;
    if (elapsed >= kReleaseTicks) {
      down_at_ = std::nullopt;
    } else if (elapsed >= kHoldTicks) {
      std::fill(rows_.begin(), rows_.end(), kAllKeysUp);
    }
  } else if (ch_.has_value()) {
    int ch = *ch_;
    ch_ = std::nullopt;
    if ((ch & kChordBit) != 0) {
      down(ch & ~kChordBit, true);
    } else if (ch >= 'A' && ch <= 'Z') {
      down(ch - ('A' - 'a'), true);
    } else {
      down(ch);
    }
  }
}

void Keyboard::down(int ch, bool shift) {
  if (ch >= kKeyMap.size()) {
    // Unknown, drop.
  } else if (const Keycode& key = kKeyMap[ch]; key.column != 0) {
    rows_[key.row] &= ~key.column;
    if (key.shift || shift) {
      rows_[0] &= ~kShiftColumn;
    }
    down_at_ = scans_;
  }
}

}  // namespace ch81
