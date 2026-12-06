#ifndef REACTOR_H
#define REACTOR_H

#include <stddef.h>

struct Instruction;

typedef enum ReactorType { REACTOR_PRIMITIVE, REACTOR_COMPOSITE } ReactorType;

typedef struct ReactorRef {
  ReactorType type;
  size_t index;
} ReactorRef;

typedef struct Reactor {
  size_t input_count;
  size_t output_count;
  const struct Instruction *d_instructions;
  const struct Instruction *r_instructions;
  size_t d_instruction_count;
  size_t r_instruction_count;
} Reactor;

#endif
