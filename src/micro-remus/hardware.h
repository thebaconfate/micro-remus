#ifndef REMUS_HARDWARE_H
#define REMUS_HARDWARE_H

#include <stddef.h>

typedef void (*UpdateFn)(void *io);

typedef struct Hardware {
  void **inputs;
  size_t input_len;
  UpdateFn *input_updaters;
  void **outputs;
  size_t output_len;
  UpdateFn *output_updaters;
} Hardware;

#endif
