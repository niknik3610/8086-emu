#ifndef SIMULATE_H
#define SIMULATE_H

#include "memory.h"
#include "types.h"

int normal_simulating_fn(Memory* mem, Instruction *instruction);
int immediate_simulating_instruction(Memory* mem, Instruction* instruction);

#endif
