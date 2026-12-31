#include "simulate.h"
#include "memory.h"
#include <cstdint>

int normal_simulating_fn(Memory* mem, Instruction *instruction) {
    // char opcode_string[20];
    // strcpy(opcode_string, opcode_to_str(instruction->op_code));
    // char reg[20] ;
    // strcpy(reg, instruction->W ? reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte]);
    // char r_m_buf[60]; 
    //
    // if ((ModeFieldEncoding) instruction->mode == RegisterMode) {
    //     const char* temp = instruction->W ? reg_to_str[instruction->r_m] : skinny_reg_to_str[instruction->r_m];
    //     snprintf(r_m_buf, 20, "%s", temp);
    // }
    // else {
    //     memory_location_to_string(instruction, r_m_buf);
    // }
    //
    // printf("%s %s, %s\n", opcode_string, instruction->D_or_S ? reg : r_m_buf, instruction->D_or_S ? r_m_buf : reg);
    // return 0;
    

    return -1;
}


int immediate_simulating_instruction(Memory* mem, Instruction* instruction) {
    uint16_t* reg = get_register_ptr(mem, (Registers_enum) instruction->instruction_specific_byte);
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
