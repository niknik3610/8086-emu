#include <cstdint>
#include <cstdio>

enum OpCode {
    MOV = 0x22, 
};
char const* opcode_to_str(OpCode code) {
    switch (code) {
        case MOV: return "MOV";
        default: return "UNK";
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
    DI
};
char const* wide_reg_to_str[8] = {
    "AX",
    "CX",
    "DX",
    "BX",
    "SP",
    "BP",
    "SI",
    "DI"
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
};
char const* skinny_reg_to_str[8] = {
    "ALow",
    "CLow",
    "DLow",
    "BLow",
    "AHigh",
    "CHigh",
    "DHigh",
    "BHigh",
};


enum ModeFieldEncoding {
    MemoryMode = 0x00,
    MemoryMode8Bit = 0x01,
    MemoryMode16Bit = 0x02,
    RegisterMode = 0x03,
};

enum RMFieldEncoding {
    BaseRegPlusSourceIndex = 0x00,
    BaseRegPlusDestIndex = 0x01,
    BasePtrPlusSourceIndex = 0x02,
    BasePtrPlusDestIndex = 0x03,
    SourceIdx = 0x04,
    DestIdx = 0x05,
    Direct = 0x06,
    BaseReg = 0x07,
};

typedef struct EncodedInstruction {
    OpCode op_code;
    bool D;                     //Is reg the Destination
    bool W;                     //Wide?
    ModeFieldEncoding mode; 
    uint8_t reg;
    uint8_t r_m;
} Instruction;

int instruction_from_binary(uint8_t *bin, int len, Instruction *out) {
    if (len < 2) {
        return -1;
    }

    OpCode op_code = (OpCode) (0x22 & bin[0] >> 2);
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

    return 0;
}

void print_instruction (Instruction *instruction) {
    const char* opcode_string = opcode_to_str(instruction->op_code);
    const char* reg = instruction->W ? wide_reg_to_str[instruction->reg] : skinny_reg_to_str[instruction->reg];
    const char* r_m; 
    switch (instruction->mode) {
        case RegisterMode: 
            r_m = instruction->W ? wide_reg_to_str[instruction->r_m] : skinny_reg_to_str[instruction->r_m];
            break;
        default:    //TODO:
            r_m = "UNK";
    }

    const char** src = instruction->D ? &r_m : &reg;
    const char** dst = instruction-> D ? &reg : &r_m;

    printf("%s %s, %s\n", opcode_string, *dst, *src);
}

int main() {
    uint8_t ins_one[2] = {0x89, 0xD9}; 
    
    Instruction out;
    instruction_from_binary(ins_one, 2, &out);
    print_instruction(&out);
    return 0;
}
