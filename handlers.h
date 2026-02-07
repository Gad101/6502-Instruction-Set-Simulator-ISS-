#ifndef HANDLERS_H
#define HANDLERS_H

#include <string>

// Forward declarations
class CPU6502;
struct Instruction;

// Function pointer type for instruction handlers
typedef void (*InstructionHandler)(CPU6502&, const Instruction&);

// Function to get the appropriate handler for a mnemonic
InstructionHandler getHandlerForMnemonic(const std::string& mnemonic);

// ==================== HANDLER DECLARATIONS ====================

// Basic handlers
void NOP_handler(CPU6502& cpu, const Instruction& instr);

// Load/Store handlers
void LDA_handler(CPU6502& cpu, const Instruction& instr);
void LDX_handler(CPU6502& cpu, const Instruction& instr);
void LDY_handler(CPU6502& cpu, const Instruction& instr);
void STA_handler(CPU6502& cpu, const Instruction& instr);
void STX_handler(CPU6502& cpu, const Instruction& instr);
void STY_handler(CPU6502& cpu, const Instruction& instr);
void BIT_handler(CPU6502& cpu, const Instruction& instr);

// Transfer handlers
void TAX_handler(CPU6502& cpu, const Instruction& instr);
void TAY_handler(CPU6502& cpu, const Instruction& instr);
void TXA_handler(CPU6502& cpu, const Instruction& instr);
void TYA_handler(CPU6502& cpu, const Instruction& instr);
void TSX_handler(CPU6502& cpu, const Instruction& instr);
void TXS_handler(CPU6502& cpu, const Instruction& instr);

// Stack handlers
void PHA_handler(CPU6502& cpu, const Instruction& instr);
void PLA_handler(CPU6502& cpu, const Instruction& instr);
void PHP_handler(CPU6502& cpu, const Instruction& instr);
void PLP_handler(CPU6502& cpu, const Instruction& instr);

// Arithmetic handlers
void ADC_handler(CPU6502& cpu, const Instruction& instr);
void SBC_handler(CPU6502& cpu, const Instruction& instr);
void INC_handler(CPU6502& cpu, const Instruction& instr);
void DEC_handler(CPU6502& cpu, const Instruction& instr);
void INX_handler(CPU6502& cpu, const Instruction& instr);
void INY_handler(CPU6502& cpu, const Instruction& instr);
void DEX_handler(CPU6502& cpu, const Instruction& instr);
void DEY_handler(CPU6502& cpu, const Instruction& instr);

// Logical handlers
void AND_handler(CPU6502& cpu, const Instruction& instr);
void ORA_handler(CPU6502& cpu, const Instruction& instr);
void EOR_handler(CPU6502& cpu, const Instruction& instr);

// Shift/Rotate handlers
void ASL_handler(CPU6502& cpu, const Instruction& instr);
void LSR_handler(CPU6502& cpu, const Instruction& instr);
void ROL_handler(CPU6502& cpu, const Instruction& instr);
void ROR_handler(CPU6502& cpu, const Instruction& instr);

// Compare handlers
void CMP_handler(CPU6502& cpu, const Instruction& instr);
void CPX_handler(CPU6502& cpu, const Instruction& instr);
void CPY_handler(CPU6502& cpu, const Instruction& instr);

// Branch handlers
void BCC_handler(CPU6502& cpu, const Instruction& instr);
void BCS_handler(CPU6502& cpu, const Instruction& instr);
void BEQ_handler(CPU6502& cpu, const Instruction& instr);
void BNE_handler(CPU6502& cpu, const Instruction& instr);
void BMI_handler(CPU6502& cpu, const Instruction& instr);
void BPL_handler(CPU6502& cpu, const Instruction& instr);
void BVC_handler(CPU6502& cpu, const Instruction& instr);
void BVS_handler(CPU6502& cpu, const Instruction& instr);

// Jump/Subroutine handlers
void JMP_handler(CPU6502& cpu, const Instruction& instr);
void JSR_handler(CPU6502& cpu, const Instruction& instr);
void RTS_handler(CPU6502& cpu, const Instruction& instr);
void RTI_handler(CPU6502& cpu, const Instruction& instr);

// Flags handlers
void CLC_handler(CPU6502& cpu, const Instruction& instr);
void SEC_handler(CPU6502& cpu, const Instruction& instr);
void CLD_handler(CPU6502& cpu, const Instruction& instr);
void SED_handler(CPU6502& cpu, const Instruction& instr);
void CLI_handler(CPU6502& cpu, const Instruction& instr);
void SEI_handler(CPU6502& cpu, const Instruction& instr);
void CLV_handler(CPU6502& cpu, const Instruction& instr);

// System handlers
void BRK_handler(CPU6502& cpu, const Instruction& instr);

#endif // HANDLERS_H