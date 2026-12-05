#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "location.h"
#include "operand.h"
#include "reactor.h"
#include <stddef.h>

typedef enum InstructionTag {
  I_ALLOCMONO,
  I_LOOKUP,
  I_SUPPLY,
  I_REACT,
  I_CONSUME,
  I_SINK,
} InstructionTag;

typedef struct InstrAllocMono {
  ReactorRef reactor;
} InstrAllocMono;

typedef struct InstrLookup {
  size_t global;
} InstrLookup;

typedef struct InstrSupply {
  Operand operand;
  Location deployment;
  size_t input;
} InstrSupply;

typedef struct InstrReact {
  Location deployment;

} InstrReact;

typedef struct InstrConsume {
  Location deployment;
  size_t output;
} InstrConsume;

typedef struct InstrSink {
  Operand operand;
  size_t output;
} InstrSink;

typedef struct Instruction {
  InstructionTag tag;
  union {
    InstrAllocMono allocmono;
    InstrLookup lookup;
    InstrSupply supply;
    InstrReact react;
    InstrConsume consume;
    InstrSink sink;
  } as;
} Instruction;

#endif
