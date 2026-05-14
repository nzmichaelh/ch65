// Copyright 2026 Michael Hope <michaelh@juju.nz>
// SPDX-License-Identifier: MIT

#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/ring_buffer.h>

#include <cstdlib>
#include <string_view>

#include "apple1/apple1.h"
#include "cores/w65c02v1.h"
#include "io/console.h"

class ZephyrConsole final : public ch65::Console {
 public:
  ZephyrConsole() {
    uart_irq_callback_user_data_set(
        uart_,
        [](auto, void* self) { static_cast<ZephyrConsole*>(self)->isr(); },
        this);
    uart_irq_rx_enable(uart_);
  }

  std::optional<uint8_t> getch() override {
    uint8_t ch;
    if (ring_buf_get(&rx_ring_, &ch, sizeof(ch)) == 1) {
      return ch;
    }
    return std::nullopt;
  }

  bool putch(char16_t ch) override {
    if (ch < 0x80) {
      uart_poll_out(uart_, ch);
    } else if (ch < 0x800) {
      uart_poll_out(uart_, 0xC0 | (ch >> 6));
      uart_poll_out(uart_, 0x80 | (ch & 0x3F));
    } else {
      uart_poll_out(uart_, 0xE0 | (ch >> 12));
      uart_poll_out(uart_, 0x80 | ((ch >> 6) & 0x3F));
      uart_poll_out(uart_, 0x80 | (ch & 0x3F));
    }
    return true;
  }

  void puts(std::string_view str) override {
    for (char ch : str) {
      putch(ch);
    }
  }

 private:
  void isr() {
    if (uart_irq_update(uart_) && uart_irq_rx_ready(uart_)) {
      uint8_t ch;
      while (uart_fifo_read(uart_, &ch, 1) == 1) {
        ring_buf_put(&rx_ring_, &ch, sizeof(ch));
      }
    }
  }

  static const device* const uart_;
  uint8_t rx_buf_[8];
  struct ring_buf rx_ring_ = RING_BUF_INIT(rx_buf_, sizeof(rx_buf_));
};

const device* const ZephyrConsole::uart_ =
    DEVICE_DT_GET(DT_CHOSEN(zephyr_shell_uart));

using Machine = ch65::W65C02v1<ch65::Apple1>;

int main(void) {
  ZephyrConsole console;
  alignas(Machine) static uint8_t machine_buf[sizeof(Machine)];
  Machine* machine = new (machine_buf) Machine(&console);

  machine->reset(0xFF00);
  for (;;) {
    machine->run();
  }

  return EXIT_SUCCESS;
}
