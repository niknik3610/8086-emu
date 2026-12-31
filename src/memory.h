#ifndef MEM_H
#define MEM_H
#include "types.h"
#include <cstdint>

#define INSTRUCTION_BUFFER_SIZE 1024
#define MEM_MASK 0xFFFFF

typedef struct InstructionMemory {
    Instruction inner[INSTRUCTION_BUFFER_SIZE];
    uint32_t head = 0;
    uint32_t last_instruction_idx;
} Memory;

void mem_push_instruction(InstructionMemory* mem, Instruction instruction);
void mem_reset_execution(InstructionMemory* mem);
Instruction* mem_get_next_instruction(InstructionMemory* mem);

#endif
