#include "parse.h"
#include "memory.h"
#include "types.h"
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
        Registers_enum::AX,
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
