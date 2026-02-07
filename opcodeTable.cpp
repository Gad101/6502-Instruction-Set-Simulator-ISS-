#include "addressingModes.h"
#include "cpu6502.h"

// GROUP 01: ALU Operations (cc = 01)
std::string OpcodeDecoder::getGroup01Mnemonic(uint8_t aaa) {
    static const std::string mnemonics[8] = {
        "ORA", "AND", "EOR", "ADC", "STA", "LDA", "CMP", "SBC"
    };
    return mnemonics[aaa];
}

AddressingMode OpcodeDecoder::getGroup01Mode(uint8_t bbb) {
    static const AddressingMode modes[8] = {
        INDEXED_INDIRECT,   // 000: (ind,X)
        ZERO_PAGE,          // 001: zpg
        IMMEDIATE,          // 010: #
        ABSOLUTE,           // 011: abs
        INDIRECT_INDEXED,   // 100: (ind),Y
        ZERO_PAGE_X,        // 101: zpg,X
        ABSOLUTE_Y,         // 110: abs,Y
        ABSOLUTE_X          // 111: abs,X
    };
    return modes[bbb];
}

OpcodeDecoder::DecodedOpcode OpcodeDecoder::decodeGroup01(uint8_t aaa, uint8_t bbb) {
    return {
        getGroup01Mnemonic(aaa),
        getGroup01Mode(bbb),
        getInstructionLength(getGroup01Mode(bbb)),
        true
    };
}

// GROUP 10: RMW Operations (cc = 10)
std::string OpcodeDecoder::getGroup10Mnemonic(uint8_t aaa) {
    static const std::string mnemonics[8] = {
        "ASL", "ROL", "LSR", "ROR", "STX", "LDX", "DEC", "INC"
    };
    return mnemonics[aaa];
}

AddressingMode OpcodeDecoder::getGroup10Mode(uint8_t bbb, uint8_t aaa) {
    // LDX: aaa=101 (5)
    if (aaa == 5) {
        static const AddressingMode ldx_modes[8] = {
            IMMEDIATE, ZERO_PAGE, IMPLIED, ABSOLUTE,
            IMPLIED, ZERO_PAGE_Y, IMPLIED, ABSOLUTE_Y
        };
        return ldx_modes[bbb];
    }

    // STX: aaa=100 (4)
    if (aaa == 4) {
        static const AddressingMode stx_modes[8] = {
            IMPLIED, ZERO_PAGE, IMPLIED, ABSOLUTE,
            IMPLIED, ZERO_PAGE_Y, IMPLIED, IMPLIED
        };
        return stx_modes[bbb];
    }

    // Standard RMW operations
    static const AddressingMode modes[8] = {
        IMMEDIATE, ZERO_PAGE, ACCUMULATOR, ABSOLUTE,
        IMPLIED, ZERO_PAGE_X, IMPLIED, ABSOLUTE_X
    };
    return modes[bbb];
}

OpcodeDecoder::DecodedOpcode OpcodeDecoder::decodeGroup10(uint8_t aaa, uint8_t bbb) {
    AddressingMode mode = getGroup10Mode(bbb, aaa);
    return {
        getGroup10Mnemonic(aaa),
        mode,
        getInstructionLength(mode),
        mode != IMPLIED
    };
}

// GROUP 00: Control/Misc (cc = 00)
OpcodeDecoder::DecodedOpcode OpcodeDecoder::decodeGroup00(uint8_t opcode) {
    uint8_t bbb = getBBB(opcode);
    uint8_t aaa = getAAA(opcode);

    // Pattern 1: Branches (xxx1 0000)
    // Check if lower nibble is 0x0 and bit 4 is set
    if ((opcode & 0x1F) == 0x10) {
        static const std::string branch_mnemonics[8] = {
            "BPL", "BMI", "BVC", "BVS", "BCC", "BCS", "BNE", "BEQ"
        };
        return {branch_mnemonics[aaa], RELATIVE, 2, true};
    }

    // Pattern 2: BIT instruction (0010 x100)
    if ((opcode & 0x9F) == 0x24) {
        return {
            "BIT",
            (opcode == 0x24) ? ZERO_PAGE : ABSOLUTE,
            (opcode == 0x24) ? 2 : 3,
            true
        };
    }

    // Pattern 3: JMP (01xx 1100)
    if (opcode == 0x4C || opcode == 0x6C) {
        return {
            "JMP",
            (opcode == 0x4C) ? ABSOLUTE : INDIRECT,
            3,
            true
            };
        }

    // Pattern 4: JSR (0010 0000)
    if (opcode == 0x20) {
        return {"JSR", ABSOLUTE, 3, true};
    }

    // Pattern 5: LDY (1010 0bbb) where cc=00
    if (aaa == 5 && (opcode & 0x03) == 0x00) {
        static const AddressingMode ldy_modes[8] = {
            IMMEDIATE, IMPLIED, IMPLIED, IMPLIED,
            ZERO_PAGE, IMPLIED, IMPLIED, IMPLIED
        };

        // Special cases for LDY
        if (bbb == 0) return {"LDY", IMMEDIATE, 2, true};
        if (bbb == 1) return {"LDY", ZERO_PAGE, 2, true};
        if (bbb == 3) return {"LDY", ABSOLUTE, 3, true};
        if (bbb == 5) return {"LDY", ZERO_PAGE_X, 2, true};
        if (bbb == 7) return {"LDY", ABSOLUTE_X, 3, true};
    }

    // Pattern 6: STY (100x x1x0)
    if (aaa == 4 && (opcode & 0x03) == 0x00) {
        if (bbb == 1) return {"STY", ZERO_PAGE, 2, true};
        if (bbb == 3) return {"STY", ABSOLUTE, 3, true};
        if (bbb == 5) return {"STY", ZERO_PAGE_X, 2, true};
    }

    // Pattern 7: CPY (110x xxb0)
    if (aaa == 6 && (opcode & 0x03) == 0x00) {
        if (bbb == 0) return {"CPY", IMMEDIATE, 2, true};
        if (bbb == 1) return {"CPY", ZERO_PAGE, 2, true};
        if (bbb == 3) return {"CPY", ABSOLUTE, 3, true};
    }

    // Pattern 8: CPX (111x xxb0)
    if (aaa == 7 && (opcode & 0x03) == 0x00) {
        if (bbb == 0) return {"CPX", IMMEDIATE, 2, true};
        if (bbb == 1) return {"CPX", ZERO_PAGE, 2, true};
        if (bbb == 3) return {"CPX", ABSOLUTE, 3, true};
    }

    // Pattern 9: Single-byte implied instructions
    // Stack operations (xx00 1000)
    if ((opcode & 0x1F) == 0x08) {
        static const std::string stack_ops[8] = {
            "PHP", "PLP", "PHA", "PLA", "DEY", "TAY", "INY", "INX"
        };
        return {stack_ops[aaa], IMPLIED, 1, true};
    }

    // Flag operations and transfers (xx01 1000)
    if ((opcode & 0x1F) == 0x18) {
        static const std::string flag_ops[8] = {
            "CLC", "SEC", "CLI", "SEI", "TYA", "CLV", "CLD", "SED"
        };
        return {flag_ops[aaa], IMPLIED, 1, true};
    }

        if ((opcode & 0x0F) == 0x0A && (opcode & 0x10) == 0x00) {
        if (opcode == 0x8A) return {"TXA", IMPLIED, 1, true};
        if (opcode == 0x9A) return {"TXS", IMPLIED, 1, true};
        if (opcode == 0xAA) return {"TAX", IMPLIED, 1, true};
        if (opcode == 0xBA) return {"TSX", IMPLIED, 1, true};
        if (opcode == 0xCA) return {"DEX", IMPLIED, 1, true};
        if (opcode == 0xEA) return {"NOP", IMPLIED, 1, true};
    }

    // Special cases
    if (opcode == 0x00) return {"BRK", IMPLIED, 1, true};
    if (opcode == 0x40) return {"RTI", IMPLIED, 1, true};
    if (opcode == 0x60) return {"RTS", IMPLIED, 1, true};

    // If nothing matched, invalid opcode
    return {"INVALID", IMPLIED, 1, false};
}

// Main Decode
OpcodeDecoder::DecodedOpcode OpcodeDecoder::decode(uint8_t opcode) {
    uint8_t cc = getCC(opcode);
    uint8_t bbb = getBBB(opcode);
    uint8_t aaa = getAAA(opcode);

    switch (cc) {
        case 0x01: return decodeGroup01(aaa, bbb);
        case 0x02: return decodeGroup10(aaa, bbb);
        case 0x00: return decodeGroup00(opcode);
        default:   return {"INVALID", IMPLIED, 1, false};
    }
}

uint8_t OpcodeDecoder::getInstructionLength(AddressingMode mode) {
    switch (mode) {
        case IMPLIED:
        case ACCUMULATOR:
            return 1;
        case IMMEDIATE:
        case ZERO_PAGE:
        case ZERO_PAGE_X:
        case ZERO_PAGE_Y:
        case INDEXED_INDIRECT:
        case INDIRECT_INDEXED:
        case RELATIVE:
            return 2;
        case ABSOLUTE:
        case ABSOLUTE_X:
        case ABSOLUTE_Y:
        case INDIRECT:
            return 3;
        default:
            return 1;
    }
}
