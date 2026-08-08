
#include "src/micro-remus/branch.h"
#include "src/micro-remus/hardware.h"
#include "src/micro-remus/program.h"
#include "src/micro-remus/types.h"
#include "src/micro-remus/value.h"
#include <stdio.h>
#include <stdlib.h>

int read_int;
int out_int;
Program program;
Hardware hardware;

void update_read(void *ptr) {
  int *int_ptr = (int *)ptr;
  *int_ptr = rand();
  printf("Updated read_int value to: %d\n", read_int);
}

void update_write(void *ptr) {
  int *intptr = (int *)ptr;
  printf("value %d", *intptr);
}

void setup() {
  read_int = rand();
  void *ipts[] = {&read_int};
  void *opts[] = {&out_int};
  void *iupts[] = {update_read};
  void *oupts[] = {update_write};
  hardware = (Hardware){.input_len = 1,
                        .inputs = ipts,
                        .input_updaters = iupts,
                        .outputs = opts,
                        .output_len = 1,
                        .output_updaters = oupts};
}

int main() {

  printf("settup\n");
  setup();
  hardware.input_updaters[0]();

  printf("branch created\n");

  return 0;
}
