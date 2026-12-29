#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/_types/_u_int16_t.h>

#include "8086sim.h"

int parse_bytes_to_instruction(uint8_t* bin, Instruction* out) {
    uint8_t op_code = *bin & 0xFC;
    InstructionParsingFunctionEnum function_idx = instruction_function_enumerator[op_code];
    return get_instruction_parsing_fn_callback[function_idx](bin, out);
}

int print_instruction(Instruction *instruction) {
    uint8_t op_code = instruction->op_code & 0xFC;
    InstructionParsingFunctionEnum function_idx = instruction_function_enumerator[op_code];
    return get_instruction_printing_fn_callback[function_idx](instruction);
}

int normal_instruction_from_binary(uint8_t *bin, Instruction *out) {
    int instruction_size = 2;
    OpCode op_code = (OpCode) (0xFC & bin[0]);
    bool D = 0x01 & bin[0] >> 1;
    bool W = 0x01 & bin[0];

    ModeFieldEncoding mode = (ModeFieldEncoding) (0x03 & bin[1] >> 6);
    uint8_t reg = 0x07 & bin[1] >> 3;
    RMFieldEncoding r_m = (RMFieldEncoding) (0x07 & bin[1]);

    uint16_t disp = 0;
    switch (mode) {
        case MemoryMode:
            if ((RMFieldEncoding) r_m == RMFieldEncoding::Direct) {
                instruction_size = 4;
                disp = bin[3] << 8 | bin[2];
            }
            else {
                instruction_size = 2;
                disp = 0;
            }
            break;
        case MemoryMode8Bit:
            instruction_size = 3;
            disp |= *(bin + 2);
            break;  
        case MemoryMode16Bit:
            instruction_size = 4;
            disp = bin[3] << 8 | bin[2];
            break;
        case RegisterMode:
            instruction_size = 2;
            disp = 0;
            break;
        case UnknownModeEncoding:
            return -1;
            break;
    }


    *out = Instruction {
        op_code,
        D,
        W,
        mode,
        reg,
        r_m,
        disp,
    };

    return instruction_size;
}

int immediate_to_reg_instruction_from_binary(uint8_t *bin, Instruction *out) {
    int instruction_size = 2;
    OpCode op_code = (OpCode) (0xF0 & bin[0]);
    bool w = 0x01 & bin[0] >> 3;
    uint8_t reg = 0x07 & bin[0];
    uint16_t disp = bin[1];

    if (w) {
        instruction_size = 3;
        disp |= bin[2] << 8;
    }

    *out = Instruction {
        op_code,
        false,
        w,
        UnknownModeEncoding,
        reg,
        UnknownRMEncoding,
        disp,
    };

    return instruction_size;
}

int immediate_to_reg_or_mem_instruction_from_binary(uint8_t *bin, Instruction *out) {
    OpCode op_code = (OpCode) (0xFE & bin[0]);
    bool s = 0x01 & bin[0] >> 1;
    bool w = 0x01 & bin[0];


    ModeFieldEncoding mode = (ModeFieldEncoding) (0x03 & bin[1] >> 6);
    SubOpcode sub_opcode = (SubOpcode) (0x07 & bin[1] >> 3);
    RMFieldEncoding r_m = (RMFieldEncoding) (0x07 & bin[1]);

    int instruction_size = 3;
    uint16_t disp = 0;
    switch (mode) {
        case MemoryMode:
            if ((RMFieldEncoding) r_m == RMFieldEncoding::Direct) {
                instruction_size += 2;

                disp = bin[3] << 8 | bin[2];
            }
            else {
                instruction_size += 0;
                disp = 0;
            }
            break;
        case MemoryMode8Bit:
            instruction_size += 1;
            disp |= *(bin + 2);
            break;  
        case MemoryMode16Bit:
            instruction_size += 2;
            disp = bin[3] << 8 | bin[2];
            break;
        case RegisterMode:
            instruction_size += 0;
            disp = 0;
            break;
        case UnknownModeEncoding:
            return -1;
            break;
    }

    uint16_t data = bin[instruction_size - 1];
    if (!s && w) {
        instruction_size += 1;
        disp |= bin[instruction_size - 1] << 8;
    }

    *out = Instruction {
        op_code,
        s,
        w,
        mode,
        sub_opcode,
        r_m,
        disp,
        data,
    };

    return instruction_size;
}

int immediate_to_acc_instruction_from_binary(uint8_t *bin, Instruction *out) {
    OpCode op_code = (OpCode) (0xFE & bin[0]);
    bool w = 0x01 & bin[0];
    int instruction_size = w ? 3 : 2;
    uint16_t disp = bin[1];
    if (w) {
       disp |= bin[2] << 8; 
    }
    *out = Instruction {
        op_code,
        false,
        w,
        UnknownModeEncoding,
        WideReg::AX,
        UnknownRMEncoding,
        disp
    };

    return instruction_size;
}

int jmp_function_from_binary(uint8_t *bin, Instruction *out) {
    OpCode op_code = (OpCode) bin[0];
    uint8_t increment = bin[1]; 

    out->op_code = op_code;
    out->instruction_specific_byte = increment;

    return 2;
}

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
    strcpy(reg, instruction->W ? wide_reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte]);
    char r_m_buf[60]; 

    if ((ModeFieldEncoding) instruction->mode == RegisterMode) {
        const char* temp = instruction->W ? wide_reg_to_str[instruction->r_m] : skinny_reg_to_str[instruction->r_m];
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
    const char* reg = instruction->W ? wide_reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte];
    printf("%s %s, %d\n", opcode_string, reg, instruction->disp);
    return 0;
}

int print_immediate_to_acc_instruction(Instruction *instruction) {
    const char* opcode_string = opcode_to_str(instruction->op_code);
    const char* reg = instruction->W ? wide_reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte];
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
    strcpy(reg, instruction->W ? wide_reg_to_str[instruction->instruction_specific_byte] : skinny_reg_to_str[instruction->instruction_specific_byte]);

    bool write_size_of_data = false;
    char r_m_buf[60]; 
    if ((ModeFieldEncoding) instruction->mode == RegisterMode) {
        const char* temp = instruction->W ? wide_reg_to_str[instruction->r_m] : skinny_reg_to_str[instruction->r_m];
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

long get_file_len(FILE* fp) {
    if (fp == nullptr) {
        printf("File pointer is null");
        return -1;
    }

    fseek(fp, 0L, SEEK_END);
    long size = ftell(fp);

    fseek(fp, 0L, SEEK_SET);
    return size;
}

void inline add_instruction_range_to_function_enum(
    uint8_t start,
    uint8_t end_inclusive,
    InstructionParsingFunctionEnum function_enum
) {
    for (uint8_t i = start; i <= end_inclusive; i++) {
        instruction_function_enumerator[i] = function_enum;
    }
}

void init_instruction_parsing_functions() {
    add_instruction_range_to_function_enum(MOV, MOV_END, NORMAL_FUNCTION);
    add_instruction_range_to_function_enum(MOV_REG_IMM, MOV_REG_IMM_END, IMMEDIATE_FUNCTION);

    add_instruction_range_to_function_enum(ADD, ADD_END, NORMAL_FUNCTION);
    add_instruction_range_to_function_enum(ADD_REG_OR_MEM_IMM, ADD_REG_OR_MEM_IMM_END, IMMEDIATE_TO_REG_OR_MEM_FUNCTION);
    add_instruction_range_to_function_enum(ADD_ACC_IMM, ADD_ACC_IMM_END, IMMEDIATE_TO_ACC_FUNCTION);

    add_instruction_range_to_function_enum(SUB, SUB_END, NORMAL_FUNCTION);
    add_instruction_range_to_function_enum(SUB_REG_OR_MEM_IMM, SUB_REG_OR_MEM_IMM_END, IMMEDIATE_TO_REG_OR_MEM_FUNCTION);
    add_instruction_range_to_function_enum(SUB_ACC_IMM, SUB_ACC_IMM_END, IMMEDIATE_TO_ACC_FUNCTION);

    add_instruction_range_to_function_enum(CMP, CMP_END, NORMAL_FUNCTION);
    add_instruction_range_to_function_enum(CMP_REG_OR_MEM_IMM, CMP_REG_OR_MEM_IMM_END, IMMEDIATE_TO_REG_OR_MEM_FUNCTION);
    add_instruction_range_to_function_enum(CMP_ACC_IMM, CMP_ACC_IMM_END, IMMEDIATE_TO_ACC_FUNCTION);

    add_instruction_range_to_function_enum(JO, JNLE, JMP_FUNCTION);
    add_instruction_range_to_function_enum(LOOPNZ, JCXZ, JMP_FUNCTION);
}

const int MIN_INSTRUCTION_SIZE = 1;
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Missing Bytecode\n");
        return -1;
    }

    init_instruction_parsing_functions();

    char* file_uri = argv[1];
    FILE* fptr = fopen(file_uri, "rb");
    if (!fptr) {
        printf("failed to open file\n");
        return -1;
    }
    
    const int BUF_SIZE = 32 * 32;
    const int MAXIMUM_INSTRUCTION_SIZE_BYTES = 6;
    int bytes_in_buffer = 0;
    int buf_pos = 0;

    uint8_t buf[BUF_SIZE];
    printf("bits 16\n");
    while (1) {
        if (bytes_in_buffer < MAXIMUM_INSTRUCTION_SIZE_BYTES && !feof(fptr)) {
            for (int i = 0; i < bytes_in_buffer; i++) {
                buf[i] = buf[BUF_SIZE - bytes_in_buffer + i];
            }

            int num_read = fread(buf + bytes_in_buffer, 1, BUF_SIZE - bytes_in_buffer, fptr);
            if (bytes_in_buffer + num_read < MIN_INSTRUCTION_SIZE) {
                break;
            }

            bytes_in_buffer += num_read;
            buf_pos = 0;
        } 

        if (bytes_in_buffer == 0 || feof(fptr) == 0) {
            break;
        }

        Instruction instruction;
        int res = parse_bytes_to_instruction(buf + buf_pos, &instruction);
        if (res < 0) {
            printf("Couldn't construct instruction from binary\n");
            break;
        }
        buf_pos += res;
        bytes_in_buffer -= res;

        res = print_instruction(&instruction);
        if (res < 0) {
            printf("Failed to print instruction\n");
            break;
        }
    }

    return 0;
}
