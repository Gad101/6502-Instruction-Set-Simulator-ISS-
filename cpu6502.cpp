#include "cpu6502.h"
#include "addressingModes.h"
#include "handlers.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <unordered_map>

using namespace std;

CPU6502::CPU6502() {
    reset();
}

void CPU6502::reset() {
    memory.fill(0);

    A   = 0;
    X   = 0;
    Y   = 0;
    SR  = 0x34;     // Typical reset state (IRQ disabled, unused bits set)
    SP  = 0xFD;     // Stack pointer reset value
    PC  = 0x0000;   // Start executing from address 0x0000
    halted = false;
}

InstructionHandler CPU6502::getHandler(const std::string& mnemonic) {
    static const std::unordered_map<std::string, InstructionHandler> handlerMap = {
        {"LDA", LDA_handler}, {"LDX", LDX_handler}, {"LDY", LDY_handler},
        {"STA", STA_handler}, {"STX", STX_handler}, {"STY", STY_handler},
        {"ADC", ADC_handler}, {"SBC", SBC_handler},
        {"AND", AND_handler}, {"ORA", ORA_handler}, {"EOR", EOR_handler},
        {"INC", INC_handler}, {"INX", INX_handler}, {"INY", INY_handler},
        {"DEC", DEC_handler}, {"DEX", DEX_handler}, {"DEY", DEY_handler},
        {"ASL", ASL_handler}, {"LSR", LSR_handler},
        {"ROL", ROL_handler}, {"ROR", ROR_handler},
        {"CMP", CMP_handler}, {"CPX", CPX_handler}, {"CPY", CPY_handler},
        {"BCC", BCC_handler}, {"BCS", BCS_handler}, {"BEQ", BEQ_handler},
        {"BNE", BNE_handler}, {"BMI", BMI_handler}, {"BPL", BPL_handler},
        {"BVC", BVC_handler}, {"BVS", BVS_handler},
        {"JMP", JMP_handler}, {"JSR", JSR_handler},
        {"RTS", RTS_handler}, {"RTI", RTI_handler},
        {"CLC", CLC_handler}, {"SEC", SEC_handler},
        {"CLD", CLD_handler}, {"SED", SED_handler},
        {"CLI", CLI_handler}, {"SEI", SEI_handler},
        {"CLV", CLV_handler},
        {"PHA", PHA_handler}, {"PLA", PLA_handler},
        {"PHP", PHP_handler}, {"PLP", PLP_handler},
        {"TAX", TAX_handler}, {"TAY", TAY_handler},
        {"TXA", TXA_handler}, {"TYA", TYA_handler},
        {"TSX", TSX_handler}, {"TXS", TXS_handler},
        {"BIT", BIT_handler}, {"BRK", BRK_handler},
        {"NOP", NOP_handler}
    };

    auto it = handlerMap.find(mnemonic);
    return (it != handlerMap.end()) ? it->second : nullptr;
}

void CPU6502::loadBinary(const string& filename) {
    ifstream file(filename, ios::binary | ios::in);
    if (!file.is_open()) {
        throw runtime_error("Error: Could not open file " + filename);
    }

    file.read(reinterpret_cast<char*>(memory.data()), MEM_SIZE);
    streamsize bytesRead = file.gcount();
    file.close();

    cout << "✅ Loaded " << bytesRead << " bytes into memory.\n";
}

void CPU6502::printState() const {
    cout << "===== CPU STATE =====\n";
    cout << "A  = $" << hex << uppercase << setw(2) << setfill('0') << (int)A << dec << "\n";
    cout << "X  = $" << hex << setw(2) << setfill('0') << (int)X << dec << "\n";
    cout << "Y  = $" << hex << setw(2) << setfill('0') << (int)Y << dec << "\n";
    cout << "SP = $" << hex << setw(2) << setfill('0') << (int)SP << dec << "\n";
    cout << "PC = $" << hex << setw(4) << setfill('0') << PC << dec << "\n";
    cout << "SR = $" << hex << setw(2) << setfill('0') << (int)SR << dec << " [";
    cout << (getFlag(FLAG_NEGATIVE)  ? 'N' : '-');
    cout << (getFlag(FLAG_OVERFLOW)  ? 'V' : '-');
    cout << '-';  // unused bit
    cout << (getFlag(FLAG_BREAK)     ? 'B' : '-');
    cout << (getFlag(FLAG_DECIMAL)   ? 'D' : '-');
    cout << (getFlag(FLAG_INTERRUPT) ? 'I' : '-');
    cout << (getFlag(FLAG_ZERO)      ? 'Z' : '-');
    cout << (getFlag(FLAG_CARRY)     ? 'C' : '-');
    cout << "]\n";
    cout << "=====================\n";
}

// Memory Access - Fixed with const
uint8_t CPU6502::readByte(uint16_t addr) const {
    return memory[addr];
}

void CPU6502::writeByte(uint16_t addr, uint8_t value) {
    memory[addr] = value;
    modifiedAddresses.insert(addr);  // Track the write
}

uint16_t CPU6502::readWord(uint16_t addr) const {
    uint8_t lo = memory[addr];
    uint8_t hi = memory[addr + 1];
    return (hi << 8) | lo;
}

void CPU6502::writeWord(uint16_t addr, uint16_t value) {
    writeByte(addr, value & 0xFF);
    writeByte(addr + 1, value >> 8);
}

// Flag Operations
void CPU6502::setFlag(uint8_t flag, bool condition) {
    if (condition) {
        SR |= flag;
    } else {
        SR &= ~flag;
    }
}

bool CPU6502::getFlag(uint8_t flag) const {
    return (SR & flag) != 0;
}

void CPU6502::updateZeroAndNegativeFlags(uint8_t value) {
    setFlag(FLAG_ZERO, value == 0);
    setFlag(FLAG_NEGATIVE, (value & 0x80) != 0);
}

// Execution Cycle
void CPU6502::step() {
    uint8_t opcode = readByte(PC);
    auto decoded = OpcodeDecoder::decode(opcode);

    // Create Instruction struct
    Instruction instr;
    instr.opcode = opcode;
    instr.mnemonic = decoded.mnemonic;
    instr.mode = decoded.mode;
    instr.bytes = decoded.length;
    instr.instructionPC = PC;

    // Read operands based on instruction length
    instr.operand1 = (decoded.length > 1) ? readByte(PC + 1) : 0;
    instr.operand2 = (decoded.length > 2) ? readByte(PC + 2) : 0;

    // Get handler from handler map
    instr.handler = getHandler(decoded.mnemonic);

    executeInstruction(instr);
}

void CPU6502::run() {
    halted = false;  // Fixed: use halted instead of running

    cout << "\n========== EXECUTION START ==========\n\n";

    while (!halted) {  // Fixed: check !halted instead of running
        step();
    }

    cout << "\n========== EXECUTION COMPLETE ==========\n";
    printState();
}

void CPU6502::executeInstruction(const Instruction& instr) {
    // Print instruction trace using the stored instruction PC
    cout << hex << uppercase << setfill('0')
         << setw(4) << instr.instructionPC << ": "
         << instr.mnemonic;

    // Print operands based on addressing mode
    switch (instr.mode) {
        case IMPLIED:
        case ACCUMULATOR:
            cout << "\n";
            break;

        case IMMEDIATE:
            cout << " #$" << setw(2) << (int)instr.operand1 << "\n";
            break;

        case ZERO_PAGE:
            cout << " $" << setw(2) << (int)instr.operand1 << "\n";
            break;

        case ZERO_PAGE_X:
            cout << " $" << setw(2) << (int)instr.operand1 << ",X\n";
            break;

        case ZERO_PAGE_Y:
            cout << " $" << setw(2) << (int)instr.operand1 << ",Y\n";
            break;

        case ABSOLUTE:
            cout << " $" << setw(2) << (int)instr.operand2
                 << setw(2) << (int)instr.operand1 << "\n";
            break;

        case ABSOLUTE_X:
            cout << " $" << setw(2) << (int)instr.operand2
                 << setw(2) << (int)instr.operand1 << ",X\n";
            break;

        case ABSOLUTE_Y:
            cout << " $" << setw(2) << (int)instr.operand2
                 << setw(2) << (int)instr.operand1 << ",Y\n";
            break;

        case INDEXED_INDIRECT:
            cout << " ($" << setw(2) << (int)instr.operand1 << ",X)\n";
            break;

        case INDIRECT_INDEXED:
            cout << " ($" << setw(2) << (int)instr.operand1 << "),Y\n";
            break;

        case RELATIVE: {
            int8_t offset = static_cast<int8_t>(instr.operand1);
            uint16_t target = (instr.instructionPC + instr.bytes) + offset;
            cout << " $" << setw(4) << target << "\n";
            break;
        }

        case INDIRECT:
            cout << " ($" << setw(2) << (int)instr.operand2
                << setw(2) << (int)instr.operand1 << ")\n";
            break;
    }

    cout << dec;  // Reset to decimal

    // Increment PC BEFORE executing handler
    PC += instr.bytes;

    // Execute handler
    if (instr.handler != nullptr) {
        instr.handler(*this, instr);
    } else {
        cerr << "ERROR: No handler for " << instr.mnemonic << "\n";
        halted = true;  // Fixed: use halted instead of running
    }
}

// Stack Operations
void CPU6502::pushByte(uint8_t value) {
    writeByte(0x0100 | SP, value);  // Stack is at 0x0100-0x01FF
    SP--;  // Stack grows downward
}

void CPU6502::pushWord(uint16_t value) {
    pushByte(value >> 8);    // Push high byte first
    pushByte(value & 0xFF);  // Push low byte second
}

uint8_t CPU6502::pullByte() {
    SP++;
    return readByte(0x0100 | SP);
}

uint16_t CPU6502::pullWord() {
    uint8_t lo = pullByte();  // Pull low byte first
    uint8_t hi = pullByte();
    return (hi << 8) | lo;
}

// Modified Memory Tracking
void CPU6502::printModifiedMemory() const {
    if (modifiedAddresses.empty()) {
        cout << "\nNo memory was modified.\n";
        return;
    }

    cout << "\n===== MODIFIED MEMORY =====\n";

    // Group consecutive addresses into ranges
    auto it = modifiedAddresses.begin();
    uint16_t rangeStart = *it;
    uint16_t rangeEnd = *it;

    for (++it; it != modifiedAddresses.end(); ++it) {
        if (*it == rangeEnd + 1) {
            rangeEnd = *it;  // Extend current range
        } else {
            // Print current range
            printMemoryRange(rangeStart, rangeEnd);
            rangeStart = rangeEnd = *it;  // Start new range
        }
    }

    // Print last range
    printMemoryRange(rangeStart, rangeEnd);
    cout << "===========================\n";
}

void CPU6502::printMemoryRange(uint16_t start, uint16_t end) const {
    cout << hex << uppercase << setfill('0');

    for (uint16_t addr = start; addr <= end; addr++) {
        if ((addr - start) % 16 == 0) {
            if (addr != start) cout << "\n";
            cout << setw(4) << addr << ": ";
        }
        cout << setw(2) << (int)memory[addr] << " ";
    }

    cout << "\n" << dec;
}

void CPU6502::clearModifiedAddresses() {
    modifiedAddresses.clear();
}

void CPU6502::handleSyscall(uint8_t syscallNumber) {
    switch (syscallNumber) {
        case 0:  // Exit
            cout << "[SYSCALL] Exit with code: " << (int)A << "\n";
            halted = true;
            break;
        default:
            cout << "[SYSCALL] Unknown syscall: " << (int)syscallNumber << "\n";
            break;
    }
}