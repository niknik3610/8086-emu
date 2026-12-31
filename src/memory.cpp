#include "memory.h"
#include "types.h"

void mem_push_instruction(InstructionMemory* mem, Instruction instruction) {
    mem->inner[mem->head] = instruction; 
    mem->head++;
}

void mem_reset_execution(InstructionMemory* mem) {
    mem->last_instruction_idx = mem->head;
    mem->head = 0;
}

Instruction* mem_get_next_instruction(InstructionMemory* mem) {
    if (mem->head >= mem->last_instruction_idx || mem->head >= INSTRUCTION_BUFFER_SIZE) {
        return nullptr;
    }
    Instruction* next_instruction = mem->inner + mem->head;
    mem->head++;

    return next_instruction;
}

