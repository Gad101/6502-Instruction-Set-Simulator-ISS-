#ifndef CPU6502_H
#define CPU6502_H

#include <cstdint>
#include <string>
#include <array>
#include <set>
#include "instructions.h"

using namespace std;

// Memory size constant
constexpr size_t MEM_SIZE = 65536;

// Flag bit positions
constexpr uint8_t FLAG_CARRY     = 0x01;
constexpr uint8_t FLAG_ZERO      = 0x02;
constexpr uint8_t FLAG_INTERRUPT = 0x04;
constexpr uint8_t FLAG_DECIMAL   = 0x08;
constexpr uint8_t FLAG_BREAK     = 0x10;
constexpr uint8_t FLAG_UNUSED    = 0x20;
constexpr uint8_t FLAG_OVERFLOW  = 0x40;
constexpr uint8_t FLAG_NEGATIVE  = 0x80;

class CPU6502 {
public:
    // Memory and registers (public for handler access)
    array<uint8_t, MEM_SIZE> memory;
    uint8_t A, X, Y, SP;
    uint16_t PC;
    uint8_t SR;

private:
    bool halted;
    std::set<uint16_t> modifiedAddresses;  // Track all written addresses

public:
    // Constructor
    CPU6502();

    // Memory operations
    uint8_t readByte(uint16_t addr) const;
    uint16_t readWord(uint16_t addr) const;
    void writeByte(uint16_t addr, uint8_t value);
    void writeWord(uint16_t addr, uint16_t value);

    // Stack operations
    void pushByte(uint8_t value);
    uint8_t pullByte();
    void pushWord(uint16_t value);
    uint16_t pullWord();

    // Flag operations
    bool getFlag(uint8_t flag) const;
    void setFlag(uint8_t flag, bool value);
    void updateZeroAndNegativeFlags(uint8_t value);

    // Execution
    void reset();
    void step();
    void run();
    void executeInstruction(const Instruction& instr);
    bool isHalted() const { return halted; }
    void halt() { halted = true; }

    // Loading and debugging
    void loadBinary(const string& filename);
    void printState() const;
    void printMemoryRange(uint16_t start, uint16_t end) const;
    void printModifiedMemory() const;
    void clearModifiedAddresses();

    // Syscall handling
    void handleSyscall(uint8_t syscallNumber);

    // Helper for instruction handlers
    InstructionHandler getHandler(const std::string& mnemonic);

    // Friend declarations for handlers
    friend class AddressingModeResolver;

    // Friend all instruction handlers
    friend void LDA_handler(CPU6502&, const Instruction&);
    friend void LDX_handler(CPU6502&, const Instruction&);
    friend void LDY_handler(CPU6502&, const Instruction&);
    friend void STA_handler(CPU6502&, const Instruction&);
    friend void STX_handler(CPU6502&, const Instruction&);
    friend void STY_handler(CPU6502&, const Instruction&);
    friend void TAX_handler(CPU6502&, const Instruction&);
    friend void TAY_handler(CPU6502&, const Instruction&);
    friend void TXA_handler(CPU6502&, const Instruction&);
    friend void TYA_handler(CPU6502&, const Instruction&);
    friend void TSX_handler(CPU6502&, const Instruction&);
    friend void TXS_handler(CPU6502&, const Instruction&);
    friend void INX_handler(CPU6502&, const Instruction&);
    friend void INY_handler(CPU6502&, const Instruction&);
    friend void DEX_handler(CPU6502&, const Instruction&);
    friend void DEY_handler(CPU6502&, const Instruction&);
    friend void ADC_handler(CPU6502&, const Instruction&);
    friend void SBC_handler(CPU6502&, const Instruction&);
    friend void AND_handler(CPU6502&, const Instruction&);
    friend void ORA_handler(CPU6502&, const Instruction&);
    friend void EOR_handler(CPU6502&, const Instruction&);
    friend void ASL_handler(CPU6502&, const Instruction&);
    friend void LSR_handler(CPU6502&, const Instruction&);
    friend void ROL_handler(CPU6502&, const Instruction&);
    friend void ROR_handler(CPU6502&, const Instruction&);
    friend void CMP_handler(CPU6502&, const Instruction&);
    friend void CPX_handler(CPU6502&, const Instruction&);
    friend void CPY_handler(CPU6502&, const Instruction&);
    friend void BCC_handler(CPU6502&, const Instruction&);
    friend void BCS_handler(CPU6502&, const Instruction&);
    friend void BEQ_handler(CPU6502&, const Instruction&);
    friend void BNE_handler(CPU6502&, const Instruction&);
    friend void BMI_handler(CPU6502&, const Instruction&);
    friend void BPL_handler(CPU6502&, const Instruction&);
    friend void BVC_handler(CPU6502&, const Instruction&);
    friend void BVS_handler(CPU6502&, const Instruction&);
    friend void JMP_handler(CPU6502&, const Instruction&);
    friend void JSR_handler(CPU6502&, const Instruction&);
    friend void RTS_handler(CPU6502&, const Instruction&);
    friend void RTI_handler(CPU6502&, const Instruction&);
    friend void CLC_handler(CPU6502&, const Instruction&);
    friend void SEC_handler(CPU6502&, const Instruction&);
    friend void CLD_handler(CPU6502&, const Instruction&);
    friend void SED_handler(CPU6502&, const Instruction&);
    friend void CLI_handler(CPU6502&, const Instruction&);
    friend void SEI_handler(CPU6502&, const Instruction&);
    friend void CLV_handler(CPU6502&, const Instruction&);
    friend void PHA_handler(CPU6502&, const Instruction&);
    friend void PLA_handler(CPU6502&, const Instruction&);
    friend void PHP_handler(CPU6502&, const Instruction&);
    friend void PLP_handler(CPU6502&, const Instruction&);
    friend void BIT_handler(CPU6502&, const Instruction&);
    friend void BRK_handler(CPU6502&, const Instruction&);
    friend void INC_handler(CPU6502&, const Instruction&);
    friend void DEC_handler(CPU6502&, const Instruction&);
    friend void NOP_handler(CPU6502&, const Instruction&);
};

#endif // CPU6502_H