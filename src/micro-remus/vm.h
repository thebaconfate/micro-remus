#ifndef VM_H
#define VM_H

#include "types/program.h"
#include "types/reactor.h"
#include "types/value.h"
#include <stdbool.h>

bool deploy_reactor(Memory *memory, const Program *program,
                    ReactorRef reactor_ref, DeploymentIndex *deployment_index);

bool evaluate_reactor(Memory *memory, const Program *program,
                      DeploymentIndex deployment_index);

#endif
