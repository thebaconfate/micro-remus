#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include "types/program.h"
#include "types/reactor.h"
#include "types/value.h"
#include <stdbool.h>
#include <stddef.h>

typedef enum PrimitiveType {
  PRIMITIVE_ADD,
  PRIMITIVE_MUL,
  PRIMITIVE_COUNT // Always keep this last in the enum as its used to declare
                  // the size of the function map
} PrimitiveType;

typedef bool (*PrimitiveFunction)(const Slot *inputs, Slot *outputs);

extern const Reactor primitives[PRIMITIVE_COUNT];
extern const PrimitiveFunction primitive_functions[PRIMITIVE_COUNT];

#endif
