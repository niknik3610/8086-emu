#include "memory.h"
#include "sim86.h"
#include "parse.cpp"
#include "print.cpp"
#include "memory.cpp"
#include <cstdint>
#include <cstdio>

int parse_bytes_to_instruction(uint8_t* bin, Instruction* out) {
    uint8_t op_code = *bin & 0xFC;
    InstructionFunctionEnum function_idx = instruction_function_enumerator[op_code];
    return get_instruction_parsing_fn_callback[function_idx](bin, out);
}

int print_instruction(Instruction *instruction) {
    uint8_t op_code = instruction->op_code & 0xFC;
    InstructionFunctionEnum function_idx = instruction_function_enumerator[op_code];
    return get_instruction_printing_fn_callback[function_idx](instruction);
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
    InstructionFunctionEnum function_enum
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
    Memory* memory = make_memory();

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

        // mem_push_instruction(&instruction_memory, instruction);
        if (res < 0) {
            printf("Failed to print instruction\n");
            break;
        }
    }

    // mem_reset_execution(&instruction_memory);
    // Instruction* instruction;
    // while ((instruction = mem_get_next_instruction(&instruction_memory)) != nullptr) {
    //     int res = print_instruction(instruction);
    //     if (res < 0) {
    //         printf("Failed to print instruction. Quitting");
    //         break;
    //     }
    // }

    return 0;
}
