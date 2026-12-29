#ifndef PARSE_H 
#define PARSE_H 

#include <cstdint>
#include <cstdio>
#include "types.h"

int normal_instruction_from_binary(uint8_t *bin, Instruction *out);
int immediate_to_reg_instruction_from_binary(uint8_t *bin, Instruction *out);
int immediate_to_reg_or_mem_instruction_from_binary(uint8_t *bin, Instruction *out);
int immediate_to_acc_instruction_from_binary(uint8_t *bin, Instruction *out);
int jmp_function_from_binary(uint8_t *bin, Instruction *out);

#endif
