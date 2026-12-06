#include "primitives.h"
#include "types/program.h"
#include "types/value.h"
#include <stdbool.h>
#include <stddef.h>

static bool primitive_add(const Slot *inputs, Slot *outputs) {
  Value v = (Value){.number = 0};
  ValueOption operand;
  for (size_t i = 0; i < 2; i++) {
    operand = inputs[i].value;
    if (operand.tag == VAL_NONE) {
      outputs[0].value = (ValueOption){.tag = VAL_NONE};
      return true;
    }
    if (operand.tag != VAL_NUMBER)
      return false;
    v.number += operand.as.number;
  }
  outputs[0].value = (ValueOption){.tag = VAL_NUMBER, .as.number = v.number};
  return true;
}

static bool primitive_mul(const Slot *inputs, Slot *outputs) {
  Value v = (Value){.number = 1};
  ValueOption operand;
  for (size_t i = 0; i < 2; i++) {
    operand = inputs[i].value;
    if (operand.tag == VAL_NONE) {
      outputs[0].value = (ValueOption){.tag = VAL_NONE};
      return true;
    }
    if (operand.tag != VAL_NUMBER)
      return false;
    v.number *= operand.as.number;
  }
  outputs[0].value = (ValueOption){.tag = VAL_NUMBER, .as.number = v.number};
  return true;
}

const Reactor primitives[PRIMITIVE_COUNT] = {
    [PRIMITIVE_ADD] = {.input_count = 2, .output_count = 1},
    [PRIMITIVE_MUL] = {.input_count = 2, .output_count = 1},
};

const PrimitiveFunction primitive_functions[PRIMITIVE_COUNT] = {
    [PRIMITIVE_ADD] = primitive_add,
    [PRIMITIVE_MUL] = primitive_mul,
};
