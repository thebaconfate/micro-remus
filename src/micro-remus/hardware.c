#include "hardware.h"
#include "stringcompare.h"
#include "value.h"

ValueOption hardware_read(Hardware *hardware, Name signal_name) {
  ValueOption result = NULL;
  if (STREQ(signal_name, "POTENTIOMETER")) {
    result = malloc(sizeof(Value));
    *result = (Value){.type = VAL_NUMBER, .as.number = rand()};
  }
  return result;
}
