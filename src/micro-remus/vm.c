#include "vm.h"
#include "primitives.h"
#include "types/instruction.h"
#include "types/location.h"
#include "types/operand.h"
#include "types/program.h"
#include "types/reactor.h"
#include "types/value.h"
#include <stdbool.h>
#include <stddef.h>

bool deploy_reactor(Memory *memory, const Program *program,
                    ReactorRef reactor_ref, DeploymentIndex *deployment_index) {
  const Reactor *reactor;
  if (reactor_ref.type == REACTOR_COMPOSITE)
    reactor = &program->reactors[reactor_ref.index];
  else if (reactor_ref.type == REACTOR_PRIMITIVE)
    reactor = &primitives[reactor_ref.index];
  else
    return false;
  size_t required_memory = reactor->input_count + reactor->d_instruction_count +
                           reactor->r_instruction_count + reactor->output_count;
  if (memory->next_deployment >= memory->deployment_count ||
      memory->next_free_slot + required_memory > memory->slot_count)
    return false;

  Deployment *deployment = &memory->deployments[memory->next_deployment];
  deployment->reactor = reactor_ref;
  deployment->is_deployed = false;
  deployment->dirty = true;
  deployment->reacted = false;
  deployment->input_memory = &memory->slots[memory->next_free_slot];
  deployment->deployment_memory =
      deployment->input_memory + reactor->input_count;
  deployment->reaction_memory =
      deployment->deployment_memory + reactor->d_instruction_count;
  deployment->output_memory =
      deployment->reaction_memory + reactor->r_instruction_count;
  *deployment_index = memory->next_deployment++;
  memory->next_free_slot += required_memory;
  return true;
}

static Slot *location_slot(Deployment *deployment, Location location) {
  switch (location.location_type) {
  case LOC_D:
    return &deployment->deployment_memory[location.index];
  case LOC_I:
    return &deployment->input_memory[location.index];
  case LOC_O:
    return &deployment->output_memory[location.index];
  case LOC_R:
    return &deployment->reaction_memory[location.index];
  }
  return NULL;
}

static ValueOption resolve_operand(Deployment *deployment,
                                   const Operand *operand) {
  switch (operand->tag) {
  case OP_LOCATION:
    return location_slot(deployment, operand->as.location)->value;
  case OP_VALUE:
    return operand->as.value;
  }
  return (ValueOption){0};
}

static bool operand_changed(Deployment *deployment, const Operand *operand) {
  switch (operand->tag) {
  case OP_LOCATION:
    return location_slot(deployment, operand->as.location)->changed;
  case OP_VALUE:
    return false;
  }
  return false;
}

static bool execute_allocmono(const InstrAllocMono *instruction, Memory *memory,
                              Slot *destination, const Program *program) {
  ReactorRef reactor_ref = instruction->reactor;
  DeploymentIndex deployment_index;
  if (!deploy_reactor(memory, program, reactor_ref, &deployment_index))
    return false;
  destination->value =
      (ValueOption){.tag = VAL_DEPLOYMENT, .as.deployment = deployment_index};
  return true;
}

static bool execute_lookup(const InstrLookup *instruction, Memory *memory,
                           Slot *destination) {
  destination->value = memory->globals[instruction->global].value;
  destination->changed = memory->globals[instruction->global].changed;
  return true;
}

static bool execute_supply(const InstrSupply *instruction, Memory *memory,
                           Deployment *deployment) {
  Slot *reference_slot = location_slot(deployment, instruction->deployment);
  DeploymentIndex remote_deployment_index = reference_slot->value.as.deployment;
  Deployment *remote_deployment = &memory->deployments[remote_deployment_index];
  Slot *remote_input = &remote_deployment->input_memory[instruction->input];
  remote_input->value = resolve_operand(deployment, &instruction->operand);
  remote_input->changed = operand_changed(deployment, &instruction->operand);
  if (remote_input->changed)
    remote_deployment->dirty = true;
  return true;
}

static bool execute_react(const InstrReact *instruction, Memory *memory,
                          Deployment *deployment, const Program *program) {
  Slot *reference_slot = location_slot(deployment, instruction->deployment);
  DeploymentIndex remote_deployment_index = reference_slot->value.as.deployment;
  Deployment *remote_deployment = &memory->deployments[remote_deployment_index];
  if (!remote_deployment->dirty) {
    remote_deployment->reacted = false;
    return true;
  }
  remote_deployment->dirty = false;
  remote_deployment->reacted = true;
  return evaluate_reactor(memory, program, remote_deployment_index);
}

static bool execute_consume(const InstrConsume *instruction, Memory *memory,
                            Deployment *deployment, Slot *destination) {
  Slot *reference_slot = location_slot(deployment, instruction->deployment);
  DeploymentIndex remote_deployment_index = reference_slot->value.as.deployment;
  Deployment *remote_deployment = &memory->deployments[remote_deployment_index];

  Slot *remote_output = &remote_deployment->output_memory[instruction->output];
  destination->value = remote_output->value;
  destination->changed = remote_deployment->reacted;
  return true;
}

static bool execute_sink(const InstrSink *instruction, Deployment *deployment) {
  Slot *sink = &deployment->output_memory[instruction->output];
  sink->value = resolve_operand(deployment, &instruction->operand);
  sink->changed = operand_changed(deployment, &instruction->operand);
  return true;
}

static bool execute_constant(const InstrConstant *instruction,
                             Slot *destination) {
  if (!destination->initialized) {
    destination->initialized = true;
    destination->value = instruction->value;
    destination->changed = true;
  }
  return true;
}

static bool execute_write(const InstrWrite *instruction,
                          Deployment *deployment) {
  Slot *target = location_slot(deployment, instruction->target);
  target->value = resolve_operand(deployment, &instruction->source);
  target->changed = operand_changed(deployment, &instruction->source);
  return true;
}

static bool execute_write_once(const InstrWriteOnce *instruction,
                               Deployment *deployment, Slot *destination) {
  if (!destination->initialized) {
    destination->initialized = true;
    Slot *target = location_slot(deployment, instruction->target);
    target->value = resolve_operand(deployment, &instruction->source);
    target->changed = true;
  }
  return true;
}

static bool execute_copy(const InstrCopy *instruction, Deployment *deployment,
                         Slot *destination) {
  if (!destination->initialized) {
    destination->initialized = true;
    destination->value = resolve_operand(deployment, &instruction->source);
    destination->changed = true;
  }
  return true;
}

bool execute_instruction(const Instruction *instruction, Memory *memory,
                         Deployment *deployment, Slot *destination,
                         const Program *program) {
  switch (instruction->tag) {
  case I_ALLOCMONO:
    return execute_allocmono(&instruction->as.allocmono, memory, destination,
                             program);
  case I_LOOKUP:
    return execute_lookup(&instruction->as.lookup, memory, destination);
  case I_SUPPLY:
    return execute_supply(&instruction->as.supply, memory, deployment);
  case I_REACT:
    return execute_react(&instruction->as.react, memory, deployment, program);
  case I_CONSUME:
    return execute_consume(&instruction->as.consume, memory, deployment,
                           destination);
  case I_SINK:
    return execute_sink(&instruction->as.sink, deployment);
  case I_CONSTANT:
    return execute_constant(&instruction->as.constant, destination);
  case I_WRITE:
    return execute_write(&instruction->as.write, deployment);
  case I_WRITE_ONCE:
    return execute_write_once(&instruction->as.write_once, deployment,
                              destination);
  case I_COPY:
    return execute_copy(&instruction->as.copy, deployment, destination);
  }
  return false;
}

bool evaluate_reactor(Memory *memory, const Program *program,
                      DeploymentIndex deployment_index) {
  Deployment *deployment = &memory->deployments[deployment_index];
  const Reactor *reactor;
  if (deployment->reactor.type == REACTOR_COMPOSITE)
    reactor = &program->reactors[deployment->reactor.index];
  else if (deployment->reactor.type == REACTOR_PRIMITIVE) {
    PrimitiveFunction primitive_reactor =
        primitive_functions[deployment->reactor.index];
    return primitive_reactor(deployment->input_memory,
                             deployment->output_memory);
  } else
    return false;
  if (!deployment->is_deployed) {
    for (size_t i = 0; i < reactor->d_instruction_count; i++) {
      if (!execute_instruction(&reactor->d_instructions[i], memory, deployment,
                               &deployment->deployment_memory[i], program))
        return false;
    }
    deployment->is_deployed = true;
  }
  for (size_t i = 0; i < reactor->r_instruction_count; i++) {
    if (!execute_instruction(&reactor->r_instructions[i], memory, deployment,
                             &deployment->reaction_memory[i], program))
      return false;
  }
  return true;
}
