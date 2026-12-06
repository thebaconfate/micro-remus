#ifndef PROGRAM_H
#define PROGRAM_H

#include "reactor.h"
#include "value.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct Program {
  const Reactor *reactors;
  size_t reactor_count;
  size_t main_index;
  size_t global_signal_count;
} Program;

typedef struct Slot {
  ValueOption value;
  bool initialized;
  bool changed;
} Slot;

typedef struct Deployment {
  ReactorRef reactor;
  bool is_deployed;
  bool dirty;
  bool reacted;
  Slot *input_memory;
  Slot *deployment_memory;
  Slot *reaction_memory;
  Slot *output_memory;
} Deployment;

typedef struct Memory {
  Slot *slots;
  size_t slot_count;
  Deployment *deployments;
  size_t deployment_count;
  Slot *globals;
  ValueOption *sinks;
  size_t next_free_slot;
  size_t next_deployment;
} Memory;
#endif
