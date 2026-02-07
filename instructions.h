#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include <cstdint>
#include <string>

// Forward declaration
class CPU6502;

// Addressing mode enum
enum AddressingMode {
    IMPLIED,
    ACCUMULATOR,
    IMMEDIATE,
    ZERO_PAGE,
    ZERO_PAGE_X,
    ZERO_PAGE_Y,
    ABSOLUTE,
    ABSOLUTE_X,
    ABSOLUTE_Y,
    INDEXED_INDIRECT,
    INDIRECT_INDEXED,
    RELATIVE,
    INDIRECT
};

// Function pointer type for instruction handlers
typedef void (*InstructionHandler)(CPU6502&, const struct Instruction&);

// Instruction structure
struct Instruction {
    uint8_t opcode;                 // Original opcode byte
    std::string mnemonic;           // Instruction name
    AddressingMode mode;            // Addressing mode (enum)
    uint8_t operand1;               // First operand byte (0 if none)
    uint8_t operand2;               // Second operand byte (0 if none)
    uint8_t bytes;                  // Total instruction length (1-3)
    uint16_t instructionPC;			//PC when instruction started
    InstructionHandler handler;     // Execution handler function
};

inline AddressingMode stringToAddressingMode(const std::string& mode) {
    if (mode == "implied") return IMPLIED;
    if (mode == "accumulator") return ACCUMULATOR;
    if (mode == "immediate") return IMMEDIATE;
    if (mode == "zeropage") return ZERO_PAGE;
    if (mode == "zeropage,X") return ZERO_PAGE_X;
    if (mode == "zeropage,Y") return ZERO_PAGE_Y;
    if (mode == "absolute") return ABSOLUTE;
    if (mode == "absolute,X") return ABSOLUTE_X;
    if (mode == "absolute,Y") return ABSOLUTE_Y;
    if (mode == "(indirect,X)") return INDEXED_INDIRECT;  // ← Fixed
    if (mode == "(indirect),Y") return INDIRECT_INDEXED;  // ← Fixed
    if (mode == "relative") return RELATIVE;
    if (mode == "indirect") return INDIRECT;
    return IMPLIED;
}
#endif // INSTRUCTIONS_H