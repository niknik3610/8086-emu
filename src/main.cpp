#include "memory.h"
#include "sim86.h"
#include "parse.cpp"
#include "print.cpp"
#include "memory.cpp"
#include "types.h"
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

static int load_file_into_memory_segment(char* file_name, MemorySegment* seg, uint32_t offset) {
    FILE *file = fopen(file_name, "rb");
    if (!file) {
        fprintf(stderr, "ERROR: Unable to open %s.\n", file_name);
        return -1;
    }

    int result = fread((void *) seg->inner, 1, MEMORY_SEGMENT_SIZE, file);
    fclose(file);
    return result;
}


const int MIN_INSTRUCTION_SIZE = 1;
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Missing Bytecode\n");
        return -1;
    }

    init_instruction_parsing_functions();
    Memory* memory = make_memory();
    print_registers(&memory->registers);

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

    uint16_t* cs_reg = get_register_ptr(memory, Registers_enum::CS);
    MemorySegment* cs_seg = get_memory_segment(memory, *cs_reg);

    int loaded_bytes = load_file_into_memory_segment(
        file_uri,
        cs_seg,
        0
    );
    if (loaded_bytes < 0) {
        return -1;
    }
    printf("loaded %d bytes into segment with type %d\n", loaded_bytes, cs_seg->type);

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
