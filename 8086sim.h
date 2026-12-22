#ifndef SIM_H
#define SIM_H

#include <cstdint>
#include <cstdio>

enum OpCode {
    ADD = 0x00,
    SUB = 0x28, 
    MOV_REG_MEM = 0x88, 
    MOV_REG_IMM = 0xB0,
    UNKNOWN_OPCODE,
};

char const* opcode_to_str(OpCode code) {
    switch (code) {
        case MOV_REG_MEM: 
        case MOV_REG_IMM: return "mov";
        case ADD: return "add";
        case SUB: return "sub";
        default: return "unk";
    }
}

enum WideReg {
    AX,
    CX,
    DX,
    BX,
    SP,
    BP,
    SI,
    DI,
    UNKNOWN_WD_REG,
};
char const* wide_reg_to_str[9] = {
    "ax",
    "cx",
    "dx",
    "bx",
    "sp",
    "bp",
    "si",
    "di",
    "unk"
};

enum SkinnyReg {
    ALow,
    CLow,
    DLow,
    BLow,
    AHigh,
    CHigh,
    DHigh,
    BHigh,
    UNKNOWN_SK_REG,
};
char const* skinny_reg_to_str[9] = {
    "al",
    "cl",
    "dl",
    "bl",
    "ah",
    "ch",
    "dh",
    "bh",
    "unk",
};


enum ModeFieldEncoding {
    MemoryMode,
    MemoryMode8Bit,
    MemoryMode16Bit,
    RegisterMode,
    UnknownModeEncoding,
};

enum RMFieldEncoding {
    BaseRegPlusSourceIndex,
    BaseRegPlusDestIndex,
    BasePtrPlusSourceIndex,
    BasePtrPlusDestIndex,
    SourceIdx,
    DestIdx,
    Direct,
    BaseReg,
    UnknownRMEncoding
};

typedef struct EncodedInstruction {
    OpCode op_code;             ///Op-code of instruction
    bool D;                     ///Is reg the Destination
    bool W;                     ///Is r_m Wide?
    ModeFieldEncoding mode;     ///How to decode r_m address
    uint8_t reg;                ///Register to use for Instruction
    uint8_t r_m;                ///Register or memory to use for instruction, use with mode
    uint16_t disp;
} Instruction;


typedef int (*instruction_parsing_fn) (uint8_t *bin, Instruction *out);
int not_implemented_parsing_fn(uint8_t *bin, Instruction *out) {
    return -1;
}
int normal_instruction_from_binary(uint8_t *bin, Instruction *out);
int immediate_to_reg_instruction_from_binary(uint8_t *bin, Instruction *out);
instruction_parsing_fn get_instruction_parsing_fn[15] = {
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    normal_instruction_from_binary,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    immediate_to_reg_instruction_from_binary,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
    not_implemented_parsing_fn,
};

typedef int (*instruction_printing_fn) (Instruction *instruction);
int not_implemented_printing_fn(Instruction *instruction) {
    return -1;
}
int print_normal_instruction(Instruction *instruction);
int print_immediate_instruction(Instruction *instruction);
instruction_printing_fn get_instruction_printing_fn[15] = {
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    print_normal_instruction,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    print_immediate_instruction,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
    not_implemented_printing_fn,
};



#endif
