#ifndef ADDRESSING_MODES_H
#define ADDRESSING_MODES_H

#include <cstdint>
#include <string>
#include "instructions.h"

// Note: AddressingMode enum is defined in instructions.h

class CPU6502;

// Opcode decoder - determines addressing mode and mnemonic from opcode
class OpcodeDecoder {
public:
    struct DecodedOpcode {
        std::string mnemonic;
        AddressingMode mode;
        uint8_t length;
        bool valid;
    };

    // Main decode function
    static DecodedOpcode decode(uint8_t opcode);

    // Group-specific decoders
    static DecodedOpcode decodeGroup01(uint8_t aaa, uint8_t bbb);
    static DecodedOpcode decodeGroup10(uint8_t aaa, uint8_t bbb);
    static DecodedOpcode decodeGroup00(uint8_t opcode);

    // Helper functions for mnemonics and modes
    static std::string getGroup01Mnemonic(uint8_t aaa);
    static AddressingMode getGroup01Mode(uint8_t bbb);

    static std::string getGroup10Mnemonic(uint8_t aaa);
    static AddressingMode getGroup10Mode(uint8_t bbb, uint8_t aaa);

    // Utility functions
    static uint8_t getInstructionLength(AddressingMode mode);

    // Bit extraction helpers (inline for performance)
    static inline uint8_t getCC(uint8_t opcode) {
        return opcode & 0x03;  // bits 0-1
    }

    static inline uint8_t getBBB(uint8_t opcode) {
        return (opcode >> 2) & 0x07;  // bits 2-4
    }

    static inline uint8_t getAAA(uint8_t opcode) {
        return (opcode >> 5) & 0x07;  // bits 5-7
    }
};

// Addressing mode resolver class
class AddressingModeResolver {
public:
    // Get the effective address and/or value for an instruction
    struct ResolvedOperand {
        uint16_t address;      // Effective address (for memory operations)
        uint8_t value;         // Resolved value (for immediate/read operations)
        bool hasAddress;       // True if address is valid
        bool hasValue;         // True if value was read
    };

    // Keep the old interface that handlers.cpp expects
    static ResolvedOperand resolve(CPU6502& cpu, const Instruction& instr);

private:
    static ResolvedOperand resolveImmediate(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveZeroPage(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveZeroPageX(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveZeroPageY(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveAbsolute(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveAbsoluteX(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveAbsoluteY(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveIndirect(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveIndexedIndirect(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveIndirectIndexed(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveAccumulator(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveImplied(CPU6502& cpu, const Instruction& instr);
    static ResolvedOperand resolveRelative(CPU6502& cpu, const Instruction& instr);
};

#endif // ADDRESSING_MODES_H