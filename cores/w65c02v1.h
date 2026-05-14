/*
 * Copyright 2026 Michael Hope <michaelh@juju.nz>
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <format>
#include <iostream>
#include <string_view>

// #define TRACK 1

namespace ch65 {

template <typename Board>
class W65C02v1 {
 public:
  W65C02v1() = default;

  template <typename... Ts>
  explicit W65C02v1(Ts&&... args) : board_(std::forward<Ts>(args)...) {}

  uint16_t pc() { return regs.pc; }

  void reset(uint16_t pc) { regs = {.s = 0xFD, .fo = 0x30, .pc = pc}; }

  void run();
  Board& board() { return board_; }

 private:
  using fast_t = std::uint_fast32_t;

  static constexpr int kCShift = 0;
  static constexpr int kZShift = 1;
  static constexpr int kIShift = 2;
  static constexpr int kDShift = 3;
  static constexpr int kBShift = 4;
  static constexpr int kVShift = 6;
  static constexpr int kNShift = 7;

  static constexpr int kCFlag = 1U << kCShift;
  static constexpr int kZFlag = 1U << kZShift;
  static constexpr int kIFlag = 1U << kIShift;
  static constexpr int kDFlag = 1U << kDShift;
  static constexpr int kBFlag = 1U << kBShift;
  static constexpr int kConstantFlag = 0x20;
  static constexpr int kVFlag = 1U << kVShift;
  static constexpr int kNFlag = 1U << kNShift;

  struct Regs {
    uint8_t a;
    uint8_t x;
    uint8_t y;
    uint8_t s;
    uint8_t fc;   // C flag
    uint8_t fnz;  // N and Z flags
    uint8_t fo;   // All other flags

    uint16_t pc;
  };

  struct Indirect {
    Board& board;
    uint16_t address;

    operator uint8_t&() {
      if (uint8_t* ptr = board.map(address); ptr != nullptr) {
        return *ptr;
      }
      return *(uint8_t*)(nullptr);
    }

    void write(uint8_t value) { board.write(address, value); }
    void write16(uint16_t value) { board.write16(address, value); }
    uint8_t read() { return board.read(address); }
    uint16_t read16() { return board.read16(address); }
  };

  Indirect indirect(uint16_t value);

  uint8_t fetch() { return board_.fetch(regs.pc++); }
  uint16_t fetch16() { return fetch() | (fetch() << 8); }

  Indirect a16() { return {.board = board_, .address = fetch16()}; }
  Indirect a16i() {
    return {.board = board_, .address = board_.read16(fetch16())};
  }
  Indirect a16_x() {
    return {.board = board_,
            .address = static_cast<uint16_t>(fetch16() + regs.x)};
  }
  Indirect a16_y() {
    return {.board = board_,
            .address = static_cast<uint16_t>(fetch16() + regs.y)};
  }
  Indirect a8() { return {.board = board_, .address = fetch()}; }
  Indirect a8i_y() {
    return {.board = board_,
            .address = static_cast<uint16_t>(board_.read16(fetch()) + regs.y)};
  }
  Indirect a8_x() {
    return {.board = board_, .address = static_cast<uint8_t>(fetch() + regs.x)};
  }
  Indirect a8_y() {
    return {.board = board_, .address = static_cast<uint8_t>(fetch() + regs.y)};
  }
  Indirect a8_xi() {
    return {.board = board_,
            .address = board_.read16(static_cast<uint8_t>(fetch() + regs.x))};
  }
  uint8_t d8() { return fetch(); }
  int8_t r8() { return static_cast<int8_t>(fetch()); }

  static constexpr uint8_t sz_flags_[256] = {
      kZFlag, 0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      0,      0,      0,      0,      0,      0,      0,
      0,      0,      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag, kNFlag,
      kNFlag, kNFlag, kNFlag, kNFlag,
  };

  void set_sz(uint8_t value) { regs.fnz = sz_flags_[value]; }

  void set_z(uint8_t value) {
    if (value == 0) {
      regs.fnz |= kZFlag;
    } else {
      regs.fnz &= ~kZFlag;
    }
  }

  void push16(uint16_t value) {
    regs.s -= 2;
    board_.write16(0x100 + static_cast<uint8_t>(regs.s + 1), value);
  }

  uint16_t pop16() {
    regs.s += 2;
    return board_.read16(0x100 + static_cast<uint8_t>(regs.s - 1));
  }

  void push8(uint8_t value) {
    board_.write(0x100 + regs.s, value);
    --regs.s;
  }

  uint8_t pop8() {
    ++regs.s;
    return board_.read(0x100 + regs.s);
  }

  void adc(uint8_t right) {
    fast_t result = regs.a + right + regs.fc;
    regs.fc = (result >> 8) & kCFlag;
    set_sz(result);
    regs.a = result;
  }
  void and_(uint8_t right) {
    regs.a &= right;
    set_sz(regs.a);
  }
  void asl(uint8_t& right) {
    fast_t result = right << 1;
    regs.fc = result >> 8;
    right = result;
    set_sz(right);
  }
  void bit(Indirect right) { bit(right.read()); }
  void bit(uint8_t right) {
    regs.fo = (regs.fo & ~kVFlag) | (right & kVFlag);
    regs.fnz = right & kNFlag;
    set_z(regs.a & right);
  }
  void br(int8_t right, bool take) {
    if (take) {
      regs.pc += right;
    }
  }
  void brk() {
    ++regs.pc;
    push16(regs.pc);
    php();
    regs.fo |= kIFlag;
    regs.pc = board_.read16(0xFFFE);
  }
  void bcc(int8_t right) { br(right, regs.fc == 0); }
  void bcs(int8_t right) { br(right, regs.fc != 0); }
  void beq(int8_t right) { br(right, (regs.fnz & kZFlag) != 0); }
  void bmi(int8_t right) { br(right, (regs.fnz & kNFlag) != 0); }
  void bne(int8_t right) { br(right, (regs.fnz & kZFlag) == 0); }
  void bpl(int8_t right) { br(right, (regs.fnz & kNFlag) == 0); }
  void bvc(uint8_t right) { br(right, (regs.fo & kVFlag) == 0); }
  void bvs(uint8_t right) { br(right, (regs.fo & kVFlag) != 0); }
  void bra(int8_t right) { br(right, true); }
  void clc() { regs.fc = 0; }
  void cld() { regs.fo &= ~kDFlag; }
  void cli() { regs.fo &= ~kIFlag; }
  void clv() { regs.fo &= ~kVFlag; }
  void cp(uint8_t left, uint8_t right) {
    fast_t result = left + (right ^ 0xFF) + 1;
    regs.fc = (result >> 8) & kCFlag;
    set_sz(result);
  }
  void cmp(uint8_t right) { cp(regs.a, right); }
  void cpx(uint8_t right) { cp(regs.x, right); }
  void cpy(uint8_t right) { cp(regs.y, right); }
  void dec(uint8_t& right) {
    --right;
    set_sz(right);
  }
  void dex() { dec(regs.x); }
  void dey() { dec(regs.y); }

  void eor(uint8_t right) {
    regs.a ^= right;
    set_sz(regs.a);
  }
  void inc(uint8_t& right) {
    ++right;
    set_sz(right);
  }
  void inx() {
    ++regs.x;
    set_sz(regs.x);
  }
  void iny() {
    ++regs.y;
    set_sz(regs.y);
  }
  void jmp(Indirect right) { regs.pc = right.address; }
  void jsr(Indirect right) {
    push16(regs.pc);
    regs.pc = right.address;
  }
  void lda(Indirect right) { lda(right.read()); }
  void lda(uint8_t right) {
    regs.a = right;
    set_sz(right);
  }
  void ldx(uint8_t right) {
    regs.x = right;
    set_sz(right);
  }
  void ldy(uint8_t right) {
    regs.y = right;
    set_sz(right);
  }
  void lsr(uint8_t& right) {
    regs.fc = right & kCFlag;
    right >>= 1;
    set_sz(right);
  }

  void nop() {}
  void ora(uint8_t right) {
    regs.a |= right;
    set_sz(regs.a);
  }
  void pha() { push8(regs.a); }
  void php() { push8(regs.fc | regs.fnz | regs.fo | kBFlag); }
  void phy() { push8(regs.y); }
  void phx() { push8(regs.x); }
  void pla() {
    regs.a = pop8();
    set_sz(regs.a);
  }
  void plp() {
    uint8_t flags = pop8();
    regs.fc = flags & kCFlag;
    regs.fnz = flags & (kNFlag | kZFlag);
    regs.fo = (flags & ~(kCFlag | kNFlag | kZFlag)) | kConstantFlag;
  }
  void plx() {
    regs.x = pop8();
    set_sz(regs.x);
  }
  void ply() {
    regs.y = pop8();
    set_sz(regs.y);
  }
  void rol(uint8_t& right) {
    fast_t result = (right << 1) | regs.fc;
    set_sz(result);
    regs.fc = (result >> 8) & kCFlag;
    right = result;
  }
  void ror(uint8_t& right) {
    fast_t result = (right >> 1) | (regs.fc << 7);
    regs.fc = right & kCFlag;
    right = result;
    set_sz(right);
  }
  void rti() {
    plp();
    regs.pc = pop16();
  }
  void rts() { regs.pc = pop16(); }
  void sbc(uint8_t right) {
    // TODO: Decimal
    fast_t value = right ^ 0xFF;
    fast_t result = regs.a + value + regs.fc;
    // TODO: overflow
    regs.fc = (result >> 8) & kCFlag;
    regs.a = result;
    set_sz(result);
  }
  void sec() { regs.fc = kCFlag; }
  void sed() { regs.fo |= kDFlag; }
  void sei() { regs.fo |= kIFlag; }
  void sta(Indirect right) { right.write(regs.a); }
  void sta(uint8_t& right) { right = regs.a; }
  void stx(Indirect right) { right.write(regs.x); };
  void stx(uint8_t& right) { right = regs.x; };
  void sty(Indirect right) { right.write(regs.y); }
  void sty(uint8_t& right) { right = regs.y; }
  void stz(Indirect right) { right.write(0); }
  void tax() {
    regs.x = regs.a;
    set_sz(regs.x);
  }
  void tay() {
    regs.y = regs.a;
    set_sz(regs.y);
  }
  void tsx() {
    regs.x = regs.s;
    set_sz(regs.x);
  }
  void txa() {
    regs.a = regs.x;
    set_sz(regs.a);
  }
  void txs() { regs.s = regs.x; }
  void tya() {
    regs.a = regs.y;
    set_sz(regs.a);
  }
  void trb(Indirect right) {
    fast_t result = ~regs.a & right.read();
    right.write(result);
    set_z(result);
  }
  void tsb(Indirect right) {
    fast_t result = regs.a | right.read();
    right.write(result);
    set_z(result);
  }
  void illegal();

  Regs regs = {};
  Board board_;
};

// Implementation

template <typename Board>
void W65C02v1<Board>::illegal() {
#if 0
  std::cerr << std::format("\nillegal near {:x}: {:x} {:x} {:x}\n", regs.pc,
                           board_.fetch(regs.pc - 2), board_.fetch(regs.pc - 1),
                           board_.fetch(regs.pc));
#endif
}

#include "w65c02v1-run.h"

}  // namespace ch65
