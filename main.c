#include "src/micro-remus/types/instruction.h"
#include "src/micro-remus/types/program.h"
#include "src/micro-remus/vm.h"
#include <inttypes.h>
#include <stdio.h>

/*
 * Test: the mcu tier of the tierless demo, written by hand.
 *
 * mcu.remus:
 *   (main@0-3 0 3 #()
 *     #((i-lookup potentiometer) (i-lookup sum) (i-lookup prod)
 *       (i-sink (rref 1) 1) (i-sink (rref 2) 2) (i-sink (rref 3) 3)))
 *
 * Indices are 0-based here, the way micro-remusc will emit them:
 * (rref 1) becomes r-slot 0, sink output 1 becomes output 0.
 */

enum { GLOBAL_POTENTIOMETER, GLOBAL_SUM, GLOBAL_PROD, GLOBAL_COUNT };

static const Instruction main_r_instructions[] = {
    {.tag = I_LOOKUP, .as.lookup = {.global = GLOBAL_POTENTIOMETER}},
    {.tag = I_LOOKUP, .as.lookup = {.global = GLOBAL_SUM}},
    {.tag = I_LOOKUP, .as.lookup = {.global = GLOBAL_PROD}},
    {.tag = I_SINK,
     .as.sink = {.operand = {.tag = OP_LOCATION,
                             .as.location = {.location_type = LOC_R,
                                             .index = 0}},
                 .output = 0}},
    {.tag = I_SINK,
     .as.sink = {.operand = {.tag = OP_LOCATION,
                             .as.location = {.location_type = LOC_R,
                                             .index = 1}},
                 .output = 1}},
    {.tag = I_SINK,
     .as.sink = {.operand = {.tag = OP_LOCATION,
                             .as.location = {.location_type = LOC_R,
                                             .index = 2}},
                 .output = 2}},
};

static const Reactor reactors[] = {
    {.input_count = 0,
     .output_count = 3,
     .d_instructions = NULL,
     .d_instruction_count = 0,
     .r_instructions = main_r_instructions,
     .r_instruction_count = 6},
};

static const Program program = {.reactors = reactors,
                                .reactor_count = 1,
                                .main_index = 0,
                                .global_signal_count = GLOBAL_COUNT};

/* Static memory: 1 deployment, 0 + 0 + 6 + 3 = 9 slots. */
#define SLOT_COUNT 9
#define DEPLOYMENT_COUNT 1

static Slot slots[SLOT_COUNT];
static Deployment deployments[DEPLOYMENT_COUNT];
static ValueOption globals[GLOBAL_COUNT];
static ValueOption sinks[3];

static Memory memory = {.slots = slots,
                        .slot_count = SLOT_COUNT,
                        .deployments = deployments,
                        .deployment_count = DEPLOYMENT_COUNT,
                        .globals = globals,
                        .sinks = sinks,
                        .next_free_slot = 0,
                        .next_deployment = 0};

static ValueOption number(Number n) {
  return (ValueOption){.tag = VAL_NUMBER, .as.number = n};
}

static void print_value(ValueOption value) {
  switch (value.tag) {
  case VAL_NONE:
    printf("none");
    return;
  case VAL_NUMBER:
    printf("%" PRId64, value.as.number);
    return;
  case VAL_BOOLEAN:
    printf(value.as.boolean ? "true" : "false");
    return;
  case VAL_DEPLOYMENT:
    printf("deployment %zu", value.as.deployment);
    return;
  }
}

int main(void) {
  DeploymentIndex main_deployment;
  ReactorRef main_ref = {.type = REACTOR_COMPOSITE,
                         .index = program.main_index};

  if (!deploy_reactor(&memory, &program, main_ref, &main_deployment)) {
    printf("error: could not deploy main\n");
    return 1;
  }

  for (Number turn = 1; turn <= 3; turn++) {
    globals[GLOBAL_POTENTIOMETER] = number(5 * turn);
    globals[GLOBAL_SUM] = number(8 * turn);
    globals[GLOBAL_PROD] = number(15 * turn);

    if (!evaluate_reactor(&memory, &program, main_deployment)) {
      printf("error: evaluating main failed in turn %" PRId64 "\n", turn);
      return 1;
    }

    Slot *outputs = deployments[main_deployment].output_memory;
    printf("turn %" PRId64 ": outputs", turn);
    for (size_t i = 0; i < reactors[0].output_count; i++) {
      printf(" ");
      print_value(outputs[i].value);
    }
    printf("\n");
  }

  printf("slots used %zu/%d, deployments used %zu/%d\n", memory.next_free_slot,
         SLOT_COUNT, memory.next_deployment, DEPLOYMENT_COUNT);
  return 0;
}
