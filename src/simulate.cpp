#include "simulate.h"
#include "memory.h"
#include "types.h"
#include <cstdint>

int mov_register_to_register(Memory* mem, Instruction *instruction) {
    //D == 0 then reg is source
    Registers_enum dst_reg_enum = (Registers_enum) (instruction->D_or_S ? instruction->instruction_specific_byte : instruction->r_m);
    Registers_enum src_reg_enum = (Registers_enum) (instruction->D_or_S ? instruction->r_m : instruction->instruction_specific_byte);

    uint16_t* dst_reg = mem_get_register_ptr(mem, dst_reg_enum);
    uint16_t* src_reg = mem_get_register_ptr(mem, src_reg_enum);

    if (instruction->W) {
        *dst_reg = *src_reg;
    }
    else if (instruction->r_m < 0x04) {     //Lower bytes 
        uint16_t data = 0x00FF & *src_reg;
        *dst_reg = *dst_reg | data;
    }
    else {                                  //Upper bytes
        uint16_t data = 0xFF00 & *src_reg;
        *dst_reg = *dst_reg | data;
    }

    return 0;
}

int mov_memory_to_register(Memory* mem, Instruction *instruction) {
    return -1;
}

int normal_simulating_fn(Memory* mem, Instruction *instruction) {
    OpCode opcode = instruction->op_code;
    if (opcode >= MOV && opcode < MOV_END && instruction->mode == RegisterMode) {
        return mov_register_to_register(mem, instruction);
    } else if (opcode >= MOV && opcode < MOV_END) {
        return mov_memory_to_register(mem, instruction);
    }
    else {
        return -1;
    }
}


int immediate_simulating_instruction(Memory* mem, Instruction* instruction) {
    uint16_t* reg = mem_get_register_ptr(mem, (Registers_enum) instruction->instruction_specific_byte);
    if (reg == nullptr) {
        return -1;
    }

    if (instruction->W) {
        *reg = instruction->disp;
    }
    else {
        uint16_t masked_val = 0x00FF & instruction->disp;
        *reg |= masked_val;
    }

    return 0;
}
