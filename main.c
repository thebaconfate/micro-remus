#include "chaai.h"
#include "src/micro-remus/hardware.h"
#include "src/micro-remus/program.h"
#include "src/micro-remus/reactors.h"
#include "src/micro-remus/remus.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>
#include <time.h>

int read_int;
int out_int;
Program program;
Hardware hardware;

static void *ipts[1];
static void *opts[1];

void update_read(void *ptr) {
  int *int_ptr = (int *)ptr;
  *int_ptr = rand();
  printf("Updated read_int value to: %d\n", read_int);
}

void update_write(void *ptr) {
  int *intptr = (int *)ptr;
  printf("value %d\n", *intptr);
}

void sleep(uint32_t ms) {
  struct timespec duration = {.tv_sec = 0, .tv_nsec = (long)ms * 10};
  struct timespec rem;

  while (thrd_sleep(&duration, &rem) == -1)
    duration = rem;
}

int main() {

  printf("setting up...\n");

  Hardware hardware = (Hardware){};
  Program program = program_new(reactors_new());
  Remus remus = remus_new(program, &hardware);

  init_remus_deployments(&remus);
  remus_start(&remus, sleep);

  printf("Finished program\n");

  return 0;
}
