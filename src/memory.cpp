#include "memory.h"
#include "types.h"
#include <cstdint>
#include <cstdlib>
#include "print.h"

// void mem_push_instruction(InstructionMemory* mem, Instruction instruction) {
//     mem->inner[mem->head] = instruction; 
//     mem->head++;
// }
//
// void mem_reset_execution(InstructionMemory* mem) {
//     mem->last_instruction_idx = mem->head;
//     mem->head = 0;
// }
//
// Instruction* mem_get_next_instruction(InstructionMemory* mem) {
//     if (mem->head >= mem->last_instruction_idx || mem->head >= INSTRUCTION_BUFFER_SIZE) {
//         return nullptr;
//     }
//     Instruction* next_instruction = mem->inner + mem->head;
//     mem->head++;
//
//     return next_instruction;
// }
//

Memory* make_memory() {
    Memory* mem = (Memory*) malloc(sizeof(Memory));

    Registers* registers = &mem->registers;
    uint16_t* code_seg = get_register_ptr(registers, CS);
    uint16_t* data_seg_reg = get_register_ptr(registers, DS);
    uint16_t* stack_seg_reg = get_register_ptr(registers, SS);
    uint16_t* extra_seg_reg = get_register_ptr(registers, ES);

    *extra_seg_reg = 0x00;
    *data_seg_reg = *extra_seg_reg + MEMORY_SEGMENT_STRIDE;
    *stack_seg_reg = *data_seg_reg + MEMORY_SEGMENT_STRIDE;
    *extra_seg_reg = *stack_seg_reg + MEMORY_SEGMENT_STRIDE;

    print_registers(&mem->registers);
    return mem;
}

uint16_t* get_register_ptr(Registers* registers, Registers_enum reg_id) {
    if (reg_id >= REGISTER_COUNT_OR_UNKNOWN) {
        return nullptr; 
    }

    return registers->inner + reg_id;
}
