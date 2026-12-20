#include <cstdint>
#include <cstdio>

enum OpCode {
    MOV = 0x22, 
};
char const* opcode_to_str(OpCode code) {
    switch (code) {
        case MOV: return "mov";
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
    DI
};
char const* wide_reg_to_str[8] = {
    "ax",
    "cx",
    "dx",
    "bx",
    "sp",
    "bp",
    "si",
    "di"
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
    "al",
    "cl",
    "dl",
    "bl",
    "ah",
    "ch",
    "dh",
    "bh",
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

const int MIN_INSTRUCTION_SIZE = 2;
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Missing Bytecode\n");
        return -1;
    }

    char* file_uri = argv[1];
    FILE* fptr = fopen(file_uri, "rb");
    if (!fptr) {
        printf("failed to open file\n");
        return -1;
    }
    
    //This will need to be increased in the future, as most instructions are larger.
    const int BUF_SIZE = 2;
    uint8_t buf[2];
    while (!feof(fptr)) {
        int num_read = fread(buf, 1, BUF_SIZE, fptr);
        if (num_read < MIN_INSTRUCTION_SIZE) {
            continue;
        }

        Instruction instruction;
        instruction_from_binary(buf, num_read, &instruction);
        print_instruction(&instruction);
    }

    return 0;
}
