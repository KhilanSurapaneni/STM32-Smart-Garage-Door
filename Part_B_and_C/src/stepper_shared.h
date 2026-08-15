#ifndef STEPPER_SHARED_H
#define STEPPER_SHARED_H

#include <stdint.h>
#define IO_SIZE 256

// Shared variables used across the system
extern volatile int step;
extern volatile int old_step;
extern int manualOverride;
// extern char buffer[IO_SIZE];

#endif
