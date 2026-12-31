#ifndef SIM_H
#define SIM_H

#include <cstdint>
#include <cstdio>

#include "parse.h"
#include "types.h"
#include "print.h"
#include "memory.h"
#include "simulate.h"

typedef int (*instruction_parsing_fn) (uint8_t *bin, Instruction *out);
enum InstructionFunctionEnum {
    NOT_IMPLEMENTED_FUNCTION = 0,
    NORMAL_FUNCTION = 1,
    IMMEDIATE_FUNCTION = 2,
    IMMEDIATE_TO_REG_OR_MEM_FUNCTION = 3,
    IMMEDIATE_TO_ACC_FUNCTION = 4,
    JMP_FUNCTION = 5,
};
static InstructionFunctionEnum instruction_function_enumerator[255];
void init_instruction_parsing_functions();

int not_implemented_parsing_fn(uint8_t *bin, Instruction *out) {
    return -1;
}

instruction_parsing_fn get_instruction_parsing_fn_callback[6] = {
    not_implemented_parsing_fn,
    normal_instruction_from_binary,
    immediate_to_reg_instruction_from_binary,
    immediate_to_reg_or_mem_instruction_from_binary,
    immediate_to_acc_instruction_from_binary,
    jmp_function_from_binary
};

typedef int (*instruction_printing_fn) (Instruction *instruction);
int not_implemented_printing_fn(Instruction *instruction) {
    return -1;
}
instruction_printing_fn get_instruction_printing_fn_callback[6] = {
    not_implemented_printing_fn,
    print_normal_instruction,
    print_immediate_instruction,
    print_immediate_reg_or_mem_instruction,
    print_immediate_to_acc_instruction,
    print_jmp_instruction
};

typedef int (*instruction_simulating_fn) (Memory* mem, Instruction *instruction);
int not_implemented_simulating_fn(Memory* mem, Instruction *instruction) {
    return -1;
}
instruction_simulating_fn get_instruction_simulating_fn_callback[3] = {
    not_implemented_simulating_fn,
    normal_simulating_fn,
    immediate_simulating_instruction,
};



#endif
