#ifndef PRINT_H
#define PRINT_H 

#include "types.h"
#include "memory.h"

int print_normal_instruction(Instruction *instruction);
int print_immediate_instruction(Instruction *instruction);
int print_immediate_reg_or_mem_instruction(Instruction *instruction);
int print_immediate_to_acc_instruction(Instruction *instruction);
int print_jmp_instruction(Instruction *instruction);

char const* opcode_to_str(OpCode code) {
    switch (code) {
        case MOV: 
        case MOV_REG_IMM: return "mov";
        case ADD: 
        case ADD_REG_OR_MEM_IMM:
        case ADD_ACC_IMM:
            return "add";
        case SUB: 
        case SUB_ACC_IMM:
            return "sub";
        case CMP: 
        case CMP_ACC_IMM: 
            return "cmp";
        case JO:
            return "jo";
        case JNO:
            return "jno";
        case JB:
            return "jb";
        case JNB:
            return "jnb";
        case JE:
            return "je";
        case JNE:
            return "jne";
        case JBE:
            return "jbe";
        case JNBE:
            return "jnbe";
        case JS:
            return "js";
        case JNS:
            return "jns";
        case JP:
            return "jp";
        case JNP:
            return "jnp";
        case JL:
            return "jl";
        case JNL:
            return "jnl";
        case JLE:
            return "jle";
        case JNLE:
            return "jnle";
        case LOOPNZ:
            return "loopnz";
        case LOOPZ:
            return "loopz";
        case LOOP:
            return "loop";
        case JCXZ:
            return "jcxz";
        default: return "unk";
    }
}

char const* reg_to_str[REGISTER_COUNT_OR_UNKNOWN + 1] = {
    "ax",
    "cx",
    "dx",
    "bx",

    "sp",
    "bp",
    "si",
    "di",

    "cs",
    "ds",
    "ss",
    "es",

    "ip",

    "unk"
};

char const* skinny_reg_to_str[9] = {
    "al",
    "cl",
    "dl",
    "bl",
    "ah",
    "ch",
    "dh",
    "bh",
    "unk",
};


void print_registers(Registers* registers);
#endif
