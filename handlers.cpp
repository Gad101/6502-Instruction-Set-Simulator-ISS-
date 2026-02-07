#include "handlers.h"
#include "cpu6502.h"
#include "instructions.h"
#include "addressingModes.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Helper macro to reduce code duplication
#define RESOLVE_OPERAND(cpu, instr) \
    AddressingModeResolver::resolve(cpu, instr)

// LOAD/STORE OPERATIONS

void LDA_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.A = op.value;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

void LDX_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.X = op.value;
    cpu.updateZeroAndNegativeFlags(cpu.X);
}

void LDY_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.Y = op.value;
    cpu.updateZeroAndNegativeFlags(cpu.Y);
}

void STA_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.writeByte(op.address, cpu.A);
}

void STX_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.writeByte(op.address, cpu.X);
}

void STY_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.writeByte(op.address, cpu.Y);
}

// TRANSFER OPERATIONS
void TAX_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.X = cpu.A;
    cpu.updateZeroAndNegativeFlags(cpu.X);
}

void TAY_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.Y = cpu.A;
    cpu.updateZeroAndNegativeFlags(cpu.Y);
}

void TXA_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.A = cpu.X;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

void TYA_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.A = cpu.Y;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

void TSX_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.X = cpu.SP;
    cpu.updateZeroAndNegativeFlags(cpu.X);
}

void TXS_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.SP = cpu.X;
}

// INCREMENT/DECREMENT OPERATIONS
void INX_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.X++;
    cpu.updateZeroAndNegativeFlags(cpu.X);
}

void INY_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.Y++;
    cpu.updateZeroAndNegativeFlags(cpu.Y);
}

void DEX_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.X--;
    cpu.updateZeroAndNegativeFlags(cpu.X);
}

void DEY_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.Y--;
    cpu.updateZeroAndNegativeFlags(cpu.Y);
}

void INC_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t value = op.value + 1;
    cpu.writeByte(op.address, value);
    cpu.updateZeroAndNegativeFlags(value);
}

void DEC_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t value = op.value - 1;
    cpu.writeByte(op.address, value);
    cpu.updateZeroAndNegativeFlags(value);
}

// ARITHMETIC OPERATIONS
void ADC_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t operand = op.value;

    uint16_t sum = cpu.A + operand + (cpu.getFlag(FLAG_CARRY) ? 1 : 0);

    cpu.setFlag(FLAG_CARRY, sum > 0xFF);
    cpu.setFlag(FLAG_OVERFLOW,
        (~(cpu.A ^ operand) & (cpu.A ^ sum) & 0x80) != 0);

    cpu.A = sum & 0xFF;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

void SBC_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t operand = op.value;

    uint16_t diff = cpu.A - operand - (cpu.getFlag(FLAG_CARRY) ? 0 : 1);

    cpu.setFlag(FLAG_CARRY, diff < 0x100);
    cpu.setFlag(FLAG_OVERFLOW,
        ((cpu.A ^ operand) & (cpu.A ^ diff) & 0x80) != 0);

    cpu.A = diff & 0xFF;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

// LOGICAL OPERATIONS
void AND_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.A &= op.value;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

void ORA_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.A |= op.value;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

void EOR_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.A ^= op.value;
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

// SHIFT AND ROTATE OPERATIONS
void ASL_handler(CPU6502& cpu, const Instruction& instr) {
    if (instr.mode == ACCUMULATOR) {
        cpu.setFlag(FLAG_CARRY, (cpu.A & 0x80) != 0);
        cpu.A <<= 1;
        cpu.updateZeroAndNegativeFlags(cpu.A);
    } else {
        auto op = RESOLVE_OPERAND(cpu, instr);
        uint8_t value = op.value;
        cpu.setFlag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        cpu.writeByte(op.address, value);
        cpu.updateZeroAndNegativeFlags(value);
    }
}

void LSR_handler(CPU6502& cpu, const Instruction& instr) {
    if (instr.mode == ACCUMULATOR) {
        cpu.setFlag(FLAG_CARRY, (cpu.A & 0x01) != 0);
        cpu.A >>= 1;
        cpu.updateZeroAndNegativeFlags(cpu.A);
    } else {
        auto op = RESOLVE_OPERAND(cpu, instr);
        uint8_t value = op.value;
        cpu.setFlag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        cpu.writeByte(op.address, value);
        cpu.updateZeroAndNegativeFlags(value);
    }
}

void ROL_handler(CPU6502& cpu, const Instruction& instr) {
    bool oldCarry = cpu.getFlag(FLAG_CARRY);

    if (instr.mode == ACCUMULATOR) {
        cpu.setFlag(FLAG_CARRY, (cpu.A & 0x80) != 0);
        cpu.A = (cpu.A << 1) | (oldCarry ? 1 : 0);
        cpu.updateZeroAndNegativeFlags(cpu.A);
    } else {
        auto op = RESOLVE_OPERAND(cpu, instr);
        uint8_t value = op.value;
        cpu.setFlag(FLAG_CARRY, (value & 0x80) != 0);
        value = (value << 1) | (oldCarry ? 1 : 0);
        cpu.writeByte(op.address, value);
        cpu.updateZeroAndNegativeFlags(value);
    }
}

void ROR_handler(CPU6502& cpu, const Instruction& instr) {
    bool oldCarry = cpu.getFlag(FLAG_CARRY);

    if (instr.mode == ACCUMULATOR) {
        cpu.setFlag(FLAG_CARRY, (cpu.A & 0x01) != 0);
        cpu.A = (cpu.A >> 1) | (oldCarry ? 0x80 : 0);
        cpu.updateZeroAndNegativeFlags(cpu.A);
    } else {
        auto op = RESOLVE_OPERAND(cpu, instr);
        uint8_t value = op.value;
        cpu.setFlag(FLAG_CARRY, (value & 0x01) != 0);
        value = (value >> 1) | (oldCarry ? 0x80 : 0);
        cpu.writeByte(op.address, value);
        cpu.updateZeroAndNegativeFlags(value);
    }
}

// COMPARE OPERATIONS
void CMP_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t operand = op.value;

    uint16_t result = cpu.A - operand;
    cpu.setFlag(FLAG_CARRY, cpu.A >= operand);
    cpu.setFlag(FLAG_ZERO, cpu.A == operand);
    cpu.setFlag(FLAG_NEGATIVE, (result & 0x80) != 0);
}

void CPX_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t operand = op.value;

    uint16_t result = cpu.X - operand;
    cpu.setFlag(FLAG_CARRY, cpu.X >= operand);
    cpu.setFlag(FLAG_ZERO, cpu.X == operand);
    cpu.setFlag(FLAG_NEGATIVE, (result & 0x80) != 0);
}

void CPY_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t operand = op.value;

    uint16_t result = cpu.Y - operand;
    cpu.setFlag(FLAG_CARRY, cpu.Y >= operand);
    cpu.setFlag(FLAG_ZERO, cpu.Y == operand);
    cpu.setFlag(FLAG_NEGATIVE, (result & 0x80) != 0);
}

// BRANCH OPERATIONS
void BCC_handler(CPU6502& cpu, const Instruction& instr) {
    if (!cpu.getFlag(FLAG_CARRY)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

void BCS_handler(CPU6502& cpu, const Instruction& instr) {
    if (cpu.getFlag(FLAG_CARRY)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

void BEQ_handler(CPU6502& cpu, const Instruction& instr) {
    if (cpu.getFlag(FLAG_ZERO)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

void BNE_handler(CPU6502& cpu, const Instruction& instr) {
    if (!cpu.getFlag(FLAG_ZERO)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

void BMI_handler(CPU6502& cpu, const Instruction& instr) {
    if (cpu.getFlag(FLAG_NEGATIVE)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

void BPL_handler(CPU6502& cpu, const Instruction& instr) {
    if (!cpu.getFlag(FLAG_NEGATIVE)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

void BVC_handler(CPU6502& cpu, const Instruction& instr) {
    if (!cpu.getFlag(FLAG_OVERFLOW)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

void BVS_handler(CPU6502& cpu, const Instruction& instr) {
    if (cpu.getFlag(FLAG_OVERFLOW)) {
        auto op = RESOLVE_OPERAND(cpu, instr);
        cpu.PC = op.address;
    }
}

// JUMP AND SUBROUTINE OPERATIONS
void JMP_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    cpu.PC = op.address;
}

void JSR_handler(CPU6502& cpu, const Instruction& instr) {
    uint16_t returnAddr = cpu.PC - 1;  // PC already incremented, so -1
    cpu.pushWord(returnAddr);
    uint16_t addr = instr.operand1 | (instr.operand2 << 8);
    cpu.PC = addr;
}

void RTS_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.PC = cpu.pullWord() + 1;
}

void RTI_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.SR = cpu.pullByte();
    cpu.PC = cpu.pullWord();
}

// FLAG OPERATIONS
void CLC_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.setFlag(FLAG_CARRY, false);
}

void SEC_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.setFlag(FLAG_CARRY, true);
}

void CLD_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.setFlag(FLAG_DECIMAL, false);
}

void SED_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.setFlag(FLAG_DECIMAL, true);
}

void CLI_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.setFlag(FLAG_INTERRUPT, false);
}

void SEI_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.setFlag(FLAG_INTERRUPT, true);
}

void CLV_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.setFlag(FLAG_OVERFLOW, false);
}

// STACK OPERATIONS
void PHA_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.pushByte(cpu.A);
}

void PLA_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.A = cpu.pullByte();
    cpu.updateZeroAndNegativeFlags(cpu.A);
}

void PHP_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.pushByte(cpu.SR | 0x30);
}

void PLP_handler(CPU6502& cpu, const Instruction& instr) {
    cpu.SR = cpu.pullByte();
}

// BIT TEST
void BIT_handler(CPU6502& cpu, const Instruction& instr) {
    auto op = RESOLVE_OPERAND(cpu, instr);
    uint8_t value = op.value;

    cpu.setFlag(FLAG_ZERO, (cpu.A & value) == 0);
    cpu.setFlag(FLAG_NEGATIVE, (value & 0x80) != 0);
    cpu.setFlag(FLAG_OVERFLOW, (value & 0x40) != 0);
}

// SYSTEM
void BRK_handler(CPU6502& cpu, const Instruction& instr) {
    // Check if this is a system call (X register has syscall ID)
    uint8_t syscallID = cpu.X;

    if (syscallID == 0) {
        // Syscall 0: exit
        cout << "\n[SYSCALL] Exit with code: " << (int)cpu.A << "\n";
        cpu.halt();
        return;
    }
    else if (syscallID == 1) {
        // Syscall 1: putc - print one character
        cout << (char)cpu.A;
        return;
    }
    else if (syscallID == 2) {
        // Syscall 2: puts - print null-terminated string
        uint16_t ptr = cpu.readByte(0x00) | (cpu.readByte(0x01) << 8);
        while (true) {
            uint8_t ch = cpu.readByte(ptr++);
            if (ch == 0) break;
            cout << (char)ch;
        }
        return;
    }
    else if (syscallID == 3) {
        // Syscall 3: puthex8 - print byte as hex
        cout << hex << uppercase << setw(2) << setfill('0') << (int)cpu.A << dec;
        return;
    }

    // Regular BRK (not a syscall)
    cpu.PC++;
    cpu.pushWord(cpu.PC);
    cpu.pushByte(cpu.SR | 0x10);
    cpu.setFlag(FLAG_INTERRUPT, true);
    cpu.PC = cpu.readWord(0xFFFE);
}

void NOP_handler(CPU6502& cpu, const Instruction& instr) {
    // Do nothing
}

// HANDLER LOOKUP
InstructionHandler getHandlerForMnemonic(const std::string& mnemonic) {
    // Load/Store
    if (mnemonic == "LDA") return LDA_handler;
    if (mnemonic == "LDX") return LDX_handler;
    if (mnemonic == "LDY") return LDY_handler;
    if (mnemonic == "STA") return STA_handler;
    if (mnemonic == "STX") return STX_handler;
    if (mnemonic == "STY") return STY_handler;

    // Transfer
    if (mnemonic == "TAX") return TAX_handler;
    if (mnemonic == "TAY") return TAY_handler;
    if (mnemonic == "TXA") return TXA_handler;
    if (mnemonic == "TYA") return TYA_handler;
    if (mnemonic == "TSX") return TSX_handler;
    if (mnemonic == "TXS") return TXS_handler;

    // Stack
    if (mnemonic == "PHA") return PHA_handler;
    if (mnemonic == "PLA") return PLA_handler;
    if (mnemonic == "PHP") return PHP_handler;
    if (mnemonic == "PLP") return PLP_handler;

    // Arithmetic
    if (mnemonic == "ADC") return ADC_handler;
    if (mnemonic == "SBC") return SBC_handler;
    if (mnemonic == "INC") return INC_handler;
    if (mnemonic == "DEC") return DEC_handler;
    if (mnemonic == "INX") return INX_handler;
    if (mnemonic == "INY") return INY_handler;
    if (mnemonic == "DEX") return DEX_handler;
    if (mnemonic == "DEY") return DEY_handler;

    // Logical
    if (mnemonic == "AND") return AND_handler;
    if (mnemonic == "ORA") return ORA_handler;
    if (mnemonic == "EOR") return EOR_handler;

    // Shift/Rotate
    if (mnemonic == "ASL") return ASL_handler;
    if (mnemonic == "LSR") return LSR_handler;
    if (mnemonic == "ROL") return ROL_handler;
    if (mnemonic == "ROR") return ROR_handler;

    // Compare
    if (mnemonic == "CMP") return CMP_handler;
    if (mnemonic == "CPX") return CPX_handler;
    if (mnemonic == "CPY") return CPY_handler;

    // Branch
    if (mnemonic == "BCC") return BCC_handler;
    if (mnemonic == "BCS") return BCS_handler;
    if (mnemonic == "BEQ") return BEQ_handler;
    if (mnemonic == "BNE") return BNE_handler;
    if (mnemonic == "BMI") return BMI_handler;
    if (mnemonic == "BPL") return BPL_handler;
    if (mnemonic == "BVC") return BVC_handler;
    if (mnemonic == "BVS") return BVS_handler;

    // Jump/Subroutine
    if (mnemonic == "JMP") return JMP_handler;
    if (mnemonic == "JSR") return JSR_handler;
    if (mnemonic == "RTS") return RTS_handler;
    if (mnemonic == "RTI") return RTI_handler;

    // Flags
    if (mnemonic == "CLC") return CLC_handler;
    if (mnemonic == "SEC") return SEC_handler;
    if (mnemonic == "CLD") return CLD_handler;
    if (mnemonic == "SED") return SED_handler;
    if (mnemonic == "CLI") return CLI_handler;
    if (mnemonic == "SEI") return SEI_handler;
    if (mnemonic == "CLV") return CLV_handler;

    // System
    if (mnemonic == "BRK") return BRK_handler;
    if (mnemonic == "NOP") return NOP_handler;
    if (mnemonic == "BIT") return BIT_handler;

    return nullptr;
}