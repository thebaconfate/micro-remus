#ifndef REMUS_INSTRUCTION_H
#define REMUS_INSTRUCTION_H

#include "location.h"
#include "operand.h"
#include "types.h"
#include "value.h"

typedef enum {
  I_ALLOC_MONO,
  I_DEF_RHO,
  I_ALLOC_RHO,
  I_TRAMPOLINE,
  I_SUPPLY,
  I_UPDATE,
  I_SCAN,
  I_REACT,
  I_CONSUME,
  I_READ,
  I_GLOBAL,
  I_SINK,
  I_MAKE_POLY,
  I_ALLOC_POLY,
  I_PRIMITIVE
} InstructionTag;

typedef struct AllocMono {
  Name name;
} AllocMono;

typedef struct DefRho {
  Name name;
} DefRho;

typedef struct AllocRho {
  Location location;
} AllocRho;

typedef struct Trampoline {
  Value value;
} Trampoline;

typedef struct Supply {
  Operand operand;
  Location location;
  Number number;
} Supply;

typedef struct Update {
  Operand operand;
  Location location;
} Update;

typedef struct Scan {
  Operand operand;
  Number number;
} Scan;

typedef struct React {
  Location location;
} React;

typedef struct Consume {
  Location location;
  Number number;
} Consume;

typedef struct Read {
  Location location;
} Read;

typedef struct Global {
  Name name;
} Global;

typedef struct Sink {
  Operand operand;
  Number number;
} Sink;

typedef struct AllocPoly {
  Operand operand;
  Location location;
} AllocPoly;

typedef struct Primitive {
  Name name;
} Primitive;

typedef struct {
  InstructionTag tag;
  union {
    AllocMono alloc_mono;
    DefRho def_rho;
    AllocRho alloc_rho;
    Trampoline trampoline;
    Supply supply;
    Update update;
    Scan scan;
    React react;
    Consume consume;
    Read read;
    Global global;
    Sink sink;
    AllocPoly alloc_poly;
    Primitive primitive;
  } as;
} Instruction;

typedef struct Instructions {
  Instruction *storage;
  size_t len;
  size_t capacity;
} Instructions;

#define INSTRUCTION_LIST(X)                                                    \
  X(alloc_mono, I_ALLOC_MONO, AllocMono)                                       \
  X(def_rho, I_DEF_RHO, DefRho)                                                \
  X(alloc_rho, I_ALLOC_RHO, AllocRho)                                          \
  X(trampoline, I_TRAMPOLINE, Trampoline)                                      \
  X(supply, I_SUPPLY, Supply)                                                  \
  X(update, I_UPDATE, Update)                                                  \
  X(scan, I_SCAN, Scan)                                                        \
  X(react, I_REACT, React)                                                     \
  X(consume, I_CONSUME, Consume)                                               \
  X(read, I_READ, Read)                                                        \
  X(global, I_GLOBAL, Global)                                                  \
  X(sink, I_SINK, Sink)                                                        \
  X(alloc_poly, I_ALLOC_POLY, AllocPoly)                                       \
  X(primitive, I_PRIMITIVE, Primitive)

#define MAKE_INSTR_CONSTRUCTOR(name, tag_enum, struct_type)                    \
  static inline Instruction inst_##name(struct_type payload) {                 \
    return (Instruction){.tag = tag_enum, .as.name = payload};                 \
  }

INSTRUCTION_LIST(MAKE_INSTR_CONSTRUCTOR)

#undef MAKE_CONSTRUCTOR
#undef INSTRUCTION_LIST

void instruction_execute(Instruction *instruction, DeploymentId deployment_id,
                         struct Remus *remus);

Instructions instructions_new();

void instructions_add(Instructions *instructions, Instruction instruction);

#endif
