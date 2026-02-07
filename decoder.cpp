#include "addressingModes.h"
#include "cpu6502.h"
#include "decoder.h"
#include "handlers.h"
#include <iostream>

Instruction Decoder::decode(uint8_t opcode, CPU6502& cpu) {
    Instruction instr;

    // Use pattern-based decoder
    auto decoded = OpcodeDecoder::decode(opcode);

    if (!decoded.valid) {
        std::cerr << "Invalid opcode: 0x" << std::hex << (int)opcode << std::dec << "\n";
        return instr;
    }

    instr.opcode = opcode;
    instr.mnemonic = decoded.mnemonic;
    instr.mode = decoded.mode;
    instr.bytes = decoded.bytes;
    instr.instructionPC = cpu.PC;

    instr.operand1 = (instr.bytes >= 2) ? cpu.readByte(cpu.PC + 1) : 0;
    instr.operand2 = (instr.bytes == 3) ? cpu.readByte(cpu.PC + 2) : 0;

    instr.handler = getHandlerForMnemonic(instr.mnemonic);

    return instr;
}