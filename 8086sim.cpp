#include <cstdint>
#include <cstdio>

#include "8086sim.h"

int parse_bytes_to_instruction(uint8_t* bin, Instruction* out) {
    uint8_t first_four = *bin >> 4;
    switch (first_four) {
        case OpCode::MOV_REG_IMM >> 4:
            return immediate_to_reg_instruction_from_binary(bin, out);
        case OpCode::MOV_REG_MEM >> 4:      //Also catches ADD & SUB
            return normal_instruction_from_binary(bin, out);
        default: return -1;
    }
}


void print_instruction(Instruction *instruction) {
    uint8_t first_four = instruction->op_code >> 4;
    switch (first_four) {
        case OpCode::MOV_REG_IMM >> 4:
            return print_immediate_instruction(instruction);
        case OpCode::MOV_REG_MEM >> 4:      //Also catches ADD & SUB
            return print_normal_instruction(instruction);
    }
}



int normal_instruction_from_binary(uint8_t *bin, Instruction *out) {
    int instruction_size = 2;
    OpCode op_code = (OpCode) (0x3F & bin[0] >> 2);
    bool D = 0x01 & bin[0] >> 1;
    bool W = 0x01 & bin[0];

    ModeFieldEncoding mode_field_encoding = (ModeFieldEncoding) (0x03 & bin[1] >> 6);

    uint8_t reg = 0x07  & bin[1] >> 3;
    uint8_t r_m = 0x07 & bin[1];

    *out = Instruction {
        op_code,
        D,
        W,
        mode_field_encoding,
        reg,
        r_m,
    };

    return instruction_size;
}

int immediate_to_reg_instruction_from_binary(uint8_t *bin, Instruction *out) {
    int instruction_size = 2;
    OpCode op_code = (OpCode) (0xF0 & bin[0]);
    bool W = 0x01 & bin[0] >> 3;
    uint8_t reg = 0x07 & bin[0];
    uint16_t disp = (uint16_t) *(bin + 1);

    if (W) {
        instruction_size = 3;
        disp |= ((uint16_t) *(bin + 2)) << 8;
    }

    *out = Instruction {
        op_code,
        false,
        W,
        UnknownModeEncoding,
        reg,
        UnknownRMEncoding,
        disp,
    };

    return instruction_size;
}

void print_normal_instruction(Instruction *instruction) {
    const char* opcode_string = opcode_to_str(instruction->op_code);
    const char* reg = instruction->W ? wide_reg_to_str[instruction->reg] : skinny_reg_to_str[instruction->reg];
    const char* r_m; 
    switch (instruction->mode) {
        case ModeFieldEncoding::RegisterMode: 
            r_m = instruction->W ? wide_reg_to_str[instruction->r_m] : skinny_reg_to_str[instruction->r_m];
            break;
        default:
            r_m = "UNK";
    }

    const char** src = instruction->D ? &r_m : &reg;
    const char** dst = instruction->D ? &reg : &r_m;

    printf("%s %s, %s\n", opcode_string, *dst, *src);
}

void print_immediate_instruction(Instruction *instruction) {
    const char* opcode_string = opcode_to_str(instruction->op_code);
    const char* reg = instruction->W ? wide_reg_to_str[instruction->reg] : skinny_reg_to_str[instruction->reg];
    printf("%s %s, %d\n", opcode_string, reg, instruction->disp);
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

const int MIN_INSTRUCTION_SIZE = 2;
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Missing Bytecode\n");
        return -1;
    }

    char* file_uri = argv[1];
    FILE* fptr = fopen(file_uri, "rb");
    if (!fptr) {
        printf("failed to open file\n");
        return -1;
    }
    
    const int BUF_SIZE = 6 * 32;
    const int MAXIMUM_INSTRUCTION_SIZE_BYTES = 6;
    int bytes_in_buffer = 0;
    int buf_pos = 0;

    uint8_t buf[BUF_SIZE];
    printf("bits 16\n");
    while (1) {
        if (feof(fptr) && bytes_in_buffer == 0) {
            break;
        }

        if (bytes_in_buffer < MAXIMUM_INSTRUCTION_SIZE_BYTES && !feof(fptr)) {
            for (int i = 0; i < bytes_in_buffer; i++) {
                buf[i] = buf[BUF_SIZE - bytes_in_buffer + i];
            }

            int num_read = fread(buf + bytes_in_buffer, 1, BUF_SIZE - bytes_in_buffer, fptr);
            if (num_read < MIN_INSTRUCTION_SIZE) {
                break;
            }

            bytes_in_buffer += num_read;
            buf_pos = 0;
        } 

        Instruction instruction;
        int res = parse_bytes_to_instruction(buf + buf_pos, &instruction);
        if (res < 0) {
            printf("Couldn't construct instruction from binary");
            break;
        }
        buf_pos += res;
        bytes_in_buffer -= res;

        print_instruction(&instruction);
    }

    return 0;
}
