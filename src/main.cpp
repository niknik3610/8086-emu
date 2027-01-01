#include "memory.h"
#include "sim86.h"
#include "parse.cpp"
#include "print.cpp"
#include "memory.cpp"
#include "simulate.cpp"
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

int simulate_instruction(Memory* mem, Instruction *instruction) {
    uint8_t op_code = instruction->op_code & 0xFC;
    InstructionFunctionEnum function_idx = instruction_function_enumerator[op_code];
    return get_instruction_simulating_fn_callback[function_idx](mem, instruction);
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
    Memory* memory = mem_make();

    uint16_t* cs_reg = mem_get_register_ptr(memory, Registers_enum::CS);
    if (cs_reg == nullptr) {
        fprintf(stderr, "failed to get CS reg");
        return -1;
    }
    MemorySegment* cs_seg = mem_get_segment(memory, *cs_reg);

    uint16_t* ip_reg = mem_get_register_ptr(memory, Registers_enum::IP);
    if (ip_reg == nullptr) {
        fprintf(stderr, "failed to get IP reg");
        return -1;
    }

    char* file_uri = argv[1];
    int loaded_bytes = load_file_into_memory_segment(
        file_uri,
        cs_seg,
        0
    );
    if (loaded_bytes < 0) {
        return -1;
    }
    // printf("loaded %d bytes into segment with type %d\n", loaded_bytes, cs_seg->type);

    printf("bits 16\n");
    Instruction instruction;
    while (loaded_bytes > 0) {
        int size = parse_bytes_to_instruction(cs_seg->inner + *ip_reg, &instruction);
        if (size <= 0) {
            fprintf(stderr, "Failed to parse next instruction");
        }

        loaded_bytes -= size;
        *ip_reg += size;

        print_instruction(&instruction);
        simulate_instruction(memory, &instruction);
    }

    printf("\n----------------\nFinished Simulating, resulting registers:\n");
    print_registers(&memory->registers);
    return 0;
}
