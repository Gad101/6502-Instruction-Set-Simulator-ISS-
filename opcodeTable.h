#ifndef OPCODE_DECODER_H
#define OPCODE_DECODER_H

#include <cstdint>
#include <string>
#include "instructions.h"

class OpcodeDecoder {
public:
    struct DecodedOpcode {
        std::string mnemonic;
        AddressingMode mode;
        uint8_t bytes;
        bool valid;
    };
    
    static DecodedOpcode decode(uint8_t opcode);
    
private:
    // Extract bit fields
    static uint8_t getCC(uint8_t opcode)  { return opcode & 0x03; }
    static uint8_t getBBB(uint8_t opcode) { return (opcode >> 2) & 0x07; }
    static uint8_t getAAA(uint8_t opcode) { return (opcode >> 5) & 0x07; }
    
    // Group decoders
    static DecodedOpcode decodeGroup01(uint8_t aaa, uint8_t bbb);  // ALU ops
    static DecodedOpcode decodeGroup10(uint8_t aaa, uint8_t bbb);  // RMW ops
    static DecodedOpcode decodeGroup00(uint8_t opcode);            // Control/misc
    
    // Addressing mode decoders for each group
    static AddressingMode getGroup01Mode(uint8_t bbb);
    static AddressingMode getGroup10Mode(uint8_t bbb, uint8_t aaa);
    
    // Mnemonic lookups
    static std::string getGroup01Mnemonic(uint8_t aaa);
    static std::string getGroup10Mnemonic(uint8_t aaa);
    
    // Instruction length calculator
    static uint8_t getInstructionLength(AddressingMode mode);
};

#endif