// Copyright 2026 Michael Hope <michaelh@juju.nz>
// SPDX-License-Identifier: MIT

#include <unistd.h>

#include <cstdlib>

#include "apple1.h"
#include "cores/w65c02v1.h"
#include "io/std_console.h"
#include "third_party/incbin/incbin.h"

int main(void) {
  ch65::StdConsole console;
  ch65::W65C02v1<ch65::Apple1> machine(&console);
  machine.reset(0xFF00);

  for (;;) {
    machine.run();
  }

  return EXIT_SUCCESS;
}
