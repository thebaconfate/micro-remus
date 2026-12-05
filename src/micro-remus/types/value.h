#ifndef VALUE_H
#define VALUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { VAL_NONE, VAL_NUMBER, VAL_BOOLEAN, VAL_DEPLOYMENT } ValueTag;

typedef size_t DeploymentIndex;
typedef int64_t Number;
typedef bool Boolean;

typedef union Value {
  Number number;
  Boolean boolean;
  DeploymentIndex deployment;
} Value;

typedef struct ValueOption {
  ValueTag tag;
  Value as;
} ValueOption;

#endif
