#ifndef REMUS_HARDWARE_H
#define REMUS_HARDWARE_H

#include "signal.h"
#include <stddef.h>

typedef void (*OutputUpdater)(ValueOption outputs);

typedef SignalEnvironment InputSignals;

typedef struct Hardware {
  InputSignals input_signals;
  OutputUpdater *output_updaters;
} Hardware;

ValueOption hardware_read(Hardware *hardware, Name signal_name);

#endif
