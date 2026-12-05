#ifndef OPERAND_H
#define OPERAND_H

#include "location.h"
#include "value.h"
typedef enum OperandTag { OP_LOCATION, OP_VALUE } OperandTag;

typedef struct Operand {
  OperandTag tag;
  union {
    ValueOption value;
    Location location;
  } as;
} Operand;

#endif
