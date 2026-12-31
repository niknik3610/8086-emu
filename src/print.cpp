#include <cstdint>
#include <cstdio>
#include <cstring>
#include "print.h"

int memory_location_to_string(Instruction* instruction, char string[60]) {
    char operand_1[20], operand_2[20], operand_3[20];

    switch ((RMFieldEncoding) instruction->r_m) {
        case BaseRegPlusSourceIndex:
            strcpy(operand_1, "bx \0");
            strcpy(operand_2, "+ si\0");
            break;
        case BaseRegPlusDestIndex:
            strcpy(operand_1, "bx \0");
            strcpy(operand_2, "+ di\0");
            break;
        case BasePtrPlusSourceIndex:
            strcpy(operand_1, "bp \0");
            strcpy(operand_2, "+ si\0");
            break;
        case BasePtrPlusDestIndex:
            strcpy(operand_1, "bp \0");
            strcpy(operand_2, "+ di\0");
            break;
        case SourceIdx:
            strcpy(operand_1, "si\0");
            strcpy(operand_2, "\0");
            break;
        case DestIdx:
            strcpy(operand_1, "di\0");
            strcpy(operand_2, "\0");
            break;
        case BaseReg:
            strcpy(operand_1, "bx\0");
            strcpy(operand_2, "\0");
            break;
        case Direct:
            if (instruction->mode == MemoryMode) {
                strcpy(operand_1, "\0");
            }
            else {
                strcpy(operand_1, "bp\0");
            }
            strcpy(operand_2, "\0");
            
            break;
        case UnknownRMEncoding:
            break;
    }


    switch (instruction->mode) {
        case MemoryMode:
            if ((RMFieldEncoding) instruction->r_m == Direct) {
                snprintf(operand_3, 20, "%d", instruction->disp); 
            }
            else {
                strcpy(operand_3, "\0");
            }
            break;
        case MemoryMode8Bit:
        case MemoryMode16Bit:
            snprintf(operand_3, 20, " + %d", instruction->disp); 
            break;
        case RegisterMode:
            return -1;
        case UnknownModeEncoding:
            break;
    }
    snprintf(string, 20, "[%s%s%s]", operand_1, operand_2, operand_3);
    return 0;
}

int print_normal_instruction(Instruction *instruction) {
    char opcode_string[20];
    strcpy(opcode_string, opcode_to_str(instruction->op_code));
    char reg[20] ;
    strcpy(reg, instruction->W ? reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte]);
    char r_m_buf[60]; 

    if ((ModeFieldEncoding) instruction->mode == RegisterMode) {
        const char* temp = instruction->W ? reg_to_str[instruction->r_m] : skinny_reg_to_str[instruction->r_m];
        snprintf(r_m_buf, 20, "%s", temp);
    }
    else {
        memory_location_to_string(instruction, r_m_buf);
    }

    printf("%s %s, %s\n", opcode_string, instruction->D_or_S ? reg : r_m_buf, instruction->D_or_S ? r_m_buf : reg);
    return 0;
}

int print_immediate_instruction(Instruction *instruction) {
    const char* opcode_string = opcode_to_str(instruction->op_code);
    const char* reg = instruction->W ? reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte];
    printf("%s %s, %d\n", opcode_string, reg, instruction->disp);
    return 0;
}

int print_immediate_to_acc_instruction(Instruction *instruction) {
    const char* opcode_string = opcode_to_str(instruction->op_code);
    const char* reg = instruction->W ? reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte];
    printf("%s %s, %d\n", opcode_string, reg, instruction->disp);
    return 0;
}

int print_immediate_reg_or_mem_instruction(Instruction *instruction) {
    char opcode_string[4]; 
    switch (instruction->instruction_specific_byte) {
        case SubCodeADD: 
            strcpy(opcode_string, "add\0");
            break;
        case SubCodeSUB:
            strcpy(opcode_string, "sub\0");
            break;
        case SubCodeCMP: 
            strcpy(opcode_string, "cmp\0");
            break;
        default: 
            strcpy(opcode_string, "unk\0");
            break;
    }

    char reg[20] ;
    strcpy(reg, instruction->W ? reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte]);

    bool write_size_of_data = false;
    char r_m_buf[60]; 
    if ((ModeFieldEncoding) instruction->mode == RegisterMode) {
        const char* temp = instruction->W ? reg_to_str[instruction->r_m] : skinny_reg_to_str[instruction->r_m];
        snprintf(r_m_buf, 20, "%s", temp);
    }
    else {
        memory_location_to_string(instruction, r_m_buf);
        write_size_of_data = true;
    }

    int16_t data;
    if (instruction->D_or_S && instruction->W) {
        data = (int16_t) instruction->data;
        bool sign_bit = data & 0x0100;
        if (sign_bit) {
            data |= 0xFF00;
        }
    }
    else if (instruction->D_or_S) {
        data = (int16_t) instruction->data;
    }
    else {
        data = instruction->data;
    } 

    const char* size_of_data = instruction->W ? " word" : " byte";
    printf("%s%s %s, %d\n", opcode_string, write_size_of_data ? size_of_data : "", r_m_buf, data);
    return 0;
}


int print_jmp_instruction(Instruction *instruction) {
    const char* opcode_str = opcode_to_str(instruction->op_code);
    int8_t displacement = instruction->instruction_specific_byte;
    printf("%s %d\n", opcode_str, displacement);
    return 0;
}

void print_registers(Registers* registers){
    for (int i = 0; i < ARRAY_SIZE(registers->inner); i++) {
        const char* reg_name = reg_to_str[i];
        uint16_t register_val = registers->inner[i];
        printf("%s: 0x%x\n", reg_name, register_val);
    }
}
