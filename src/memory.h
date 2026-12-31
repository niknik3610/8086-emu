#ifndef MEM_H
#define MEM_H
#include "types.h"
#include <cstdint>

#define MEM_MASK 0xFFFFF

#define TOTAL_MEMORY_SIZE 1024 * 1024
#define MEMORY_SEGMENT_SIZE 64 * 1024
#define MEMORY_SEGMENT_COUNT TOTAL_MEMORY_SIZE / MEMORY_SEGMENT_SIZE 
#define MEMORY_SEGMENT_STRIDE (MEMORY_SEGMENT_SIZE >> 4) 

typedef struct Registers_t {
    uint16_t inner[REGISTER_COUNT_OR_UNKNOWN];
} Registers;

uint16_t* get_register_ptr(Registers* registers, Registers_enum reg_id);
void print_registers(Registers* registers);

enum MemorySegmentType {
    MemorySegmentType_Data,
    MemorySegmentType_Code,
    MemorySegmentType_Stack,
    MemorySegmentType_Extra,
};

typedef struct MemorySegment_t {
    MemorySegmentType type;
    uint8_t inner[MEMORY_SEGMENT_SIZE];
} MemorySegment;

typedef struct Memory_t {
    MemorySegment* segments[MEMORY_SEGMENT_COUNT];
    Registers registers;
} Memory;

Memory* make_memory();

// void mem_push_instruction(InstructionMemory* mem, Instruction instruction);
// void mem_reset_execution(InstructionMemory* mem);
// Instruction* mem_get_next_instruction(InstructionMemory* mem);

#endif
