#ifndef TYPES_H
#define TYPES_H
#include <cstdint>

#define ARRAY_SIZE(arr) sizeof(arr) / sizeof(arr[0])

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

enum Registers_enum: uint16_t {
    AX,
    CX,
    DX,
    BX,

    SP,
    BP,
    SI,
    DI,

    CS,
    DS,
    SS,
    ES,

    IP,

    REGISTER_COUNT_OR_UNKNOWN,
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

typedef struct Instruction {
    OpCode op_code;             ///Op-code of instruction
    bool D_or_S;                ///Is reg the Destination, or is data signed?
    bool W;                     ///Is r_m Wide?
    ModeFieldEncoding mode;     ///How to decode r_m address
    uint8_t instruction_specific_byte;  ///Register, or sub_opcode, or 8-bit *signed* increment.
    RMFieldEncoding r_m;        ///Register or memory to use for instruction, use with mode
    uint16_t disp;
    uint16_t data;
} Instruction;

#endif
