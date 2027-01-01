#include "memory.h"
#include "types.h"
#include <cstdint>
#include <cstdlib>

Memory* mem_make() {
    Memory* mem = (Memory*) malloc(sizeof(Memory));

    uint16_t* code_seg_reg = mem_get_register_ptr(mem, CS);
    uint16_t* data_seg_reg = mem_get_register_ptr(mem, DS);
    uint16_t* stack_seg_reg = mem_get_register_ptr(mem, SS);
    uint16_t* extra_seg_reg = mem_get_register_ptr(mem, ES);

    *code_seg_reg = 0 * MEMORY_SEGMENT_STRIDE;
    mem->segments[0] = MemorySegment {
        MemorySegmentType_Code,
        *code_seg_reg,
        0,
    };

    *data_seg_reg =  1 * MEMORY_SEGMENT_STRIDE;
    mem->segments[1] = MemorySegment {
        MemorySegmentType_Data,
        *data_seg_reg,
        0,
    };

    *stack_seg_reg = 2 * MEMORY_SEGMENT_STRIDE;
    mem->segments[2] = MemorySegment {
        MemorySegmentType_Stack,
        *stack_seg_reg,
        0,
    };

    *extra_seg_reg = 3 * MEMORY_SEGMENT_STRIDE;
    mem->segments[3] = MemorySegment {
        MemorySegmentType_Extra,
        *extra_seg_reg,
    };

    return mem;
}

uint16_t* mem_get_register_ptr(Memory* memory, Registers_enum reg_id) {
    if (reg_id >= REGISTER_COUNT_OR_UNKNOWN) {
        return nullptr; 
    }

    return memory->registers.inner + reg_id;
}

MemorySegment* mem_get_segment(Memory* memory, uint16_t address) {
    int seg_number = address >> 12;
    return memory->segments + seg_number;
}
