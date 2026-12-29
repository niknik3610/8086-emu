#ifndef SIM_H
#define SIM_H

#include <cstdint>
#include <cstdio>

enum OpCode {
    ADD = 0x00,
    ADD_END = 0x03,
    ADD_REG_OR_MEM_IMM = 0x80,
    ADD_REG_OR_MEM_IMM_END = 0x83,
    ADD_ACC_IMM = 0x04,
    ADD_ACC_IMM_END = 0x05,

    SUB = 0x28, 
    SUB_END = 0x2B,
    SUB_REG_OR_MEM_IMM = 0x80, 
    SUB_REG_OR_MEM_IMM_END = 0x83, 
    SUB_ACC_IMM = 0x2C, 
    SUB_ACC_IMM_END = 0x2D, 

    CMP = 0x38,
    CMP_END = 0x3B,
    CMP_REG_OR_MEM_IMM = 0x80,
    CMP_REG_OR_MEM_IMM_END = 0x83,
    CMP_ACC_IMM = 0x3C, 
    CMP_ACC_IMM_END = 0x3D, 

    MOV = 0x88, 
    MOV_END = 0x8B, 
    MOV_REG_IMM = 0xB0,
    MOV_REG_IMM_END = 0xBF,

    JO = 0x70,
    JNO = 0x71,
    JB = 0x72,
    JNB = 0x73,
    JE = 0x74,
    JNE = 0x75,
    JBE = 0x76,
    JNBE = 0x77,
    JS = 0x78,
    JNS = 0x79,
    JP = 0x7A,
    JNP = 0x7B,
    JL = 0x7C,
    JNL = 0x7D,
    JLE = 0x7E,
    JNLE = 0x7F,

    LOOPNZ = 0xE0,
    LOOPZ = 0xE1,
    LOOP = 0xE2,
    JCXZ = 0xE3,

    UNKNOWN_OPCODE,
};

char const* opcode_to_str(OpCode code) {
    switch (code) {
        case MOV: 
        case MOV_REG_IMM: return "mov";
        case ADD: 
        case ADD_REG_OR_MEM_IMM:
        case ADD_ACC_IMM:
            return "add";
        case SUB: 
        case SUB_ACC_IMM:
            return "sub";
        case CMP: 
        case CMP_ACC_IMM: 
            return "cmp";
        case JO:
            return "jo";
        case JNO:
            return "jno";
        case JB:
            return "jb";
        case JNB:
            return "jnb";
        case JE:
            return "je";
        case JNE:
            return "jne";
        case JBE:
            return "jbe";
        case JNBE:
            return "jnbe";
        case JS:
            return "js";
        case JNS:
            return "jns";
        case JP:
            return "jp";
        case JNP:
            return "jnp";
        case JL:
            return "jl";
        case JNL:
            return "jnl";
        case JLE:
            return "jle";
        case JNLE:
            return "jnle";
        case LOOPNZ:
            return "loopnz";
        case LOOPZ:
            return "loopz";
        case LOOP:
            return "loop";
        case JCXZ:
            return "jcxz";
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

enum SubOpcode: uint8_t {
    SubCodeADD = 0x00,
    SubCodeSUB = 0x05,
    SubCodeCMP = 0x07,
};

typedef struct EncodedInstruction {
    OpCode op_code;             ///Op-code of instruction
    bool D_or_S;                ///Is reg the Destination, or is data signed?
    bool W;                     ///Is r_m Wide?
    ModeFieldEncoding mode;     ///How to decode r_m address
    uint8_t instruction_specific_byte;  ///Register, or sub_opcode, or 8-bit *signed* increment.
    RMFieldEncoding r_m;        ///Register or memory to use for instruction, use with mode
    uint16_t disp;
    uint16_t data;
} Instruction;


typedef int (*instruction_parsing_fn) (uint8_t *bin, Instruction *out);
enum InstructionParsingFunctionEnum {
    NOT_IMPLEMENTED_FUNCTION = 0,
    NORMAL_FUNCTION = 1,
    IMMEDIATE_FUNCTION = 2,
    IMMEDIATE_TO_REG_OR_MEM_FUNCTION = 3,
    IMMEDIATE_TO_ACC_FUNCTION = 4,
    JMP_FUNCTION = 5,
};
static InstructionParsingFunctionEnum instruction_function_enumerator[255];
void init_instruction_parsing_functions();

int not_implemented_parsing_fn(uint8_t *bin, Instruction *out) {
    return -1;
}
int normal_instruction_from_binary(uint8_t *bin, Instruction *out);
int immediate_to_reg_instruction_from_binary(uint8_t *bin, Instruction *out);
int immediate_to_reg_or_mem_instruction_from_binary(uint8_t *bin, Instruction *out);
int immediate_to_acc_instruction_from_binary(uint8_t *bin, Instruction *out);
int jmp_function_from_binary(uint8_t *bin, Instruction *out);

instruction_parsing_fn get_instruction_parsing_fn_callback[6] = {
    not_implemented_parsing_fn,
    normal_instruction_from_binary,
    immediate_to_reg_instruction_from_binary,
    immediate_to_reg_or_mem_instruction_from_binary,
    immediate_to_acc_instruction_from_binary,
    jmp_function_from_binary
};

typedef int (*instruction_printing_fn) (Instruction *instruction);
int not_implemented_printing_fn(Instruction *instruction) {
    return -1;
}
int print_normal_instruction(Instruction *instruction);
int print_immediate_instruction(Instruction *instruction);
int print_immediate_reg_or_mem_instruction(Instruction *instruction);
int print_immediate_to_acc_instruction(Instruction *instruction);
int print_jmp_instruction(Instruction *instruction);
instruction_printing_fn get_instruction_printing_fn_callback[6] = {
    not_implemented_printing_fn,
    print_normal_instruction,
    print_immediate_instruction,
    print_immediate_reg_or_mem_instruction,
    print_immediate_to_acc_instruction,
    print_jmp_instruction
};


#endif
