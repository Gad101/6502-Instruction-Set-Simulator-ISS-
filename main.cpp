#include "cpu6502.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {

    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <machine_code_file_name>" << endl;
        return 1;
    }

    try {
        CPU6502 cpu;
        cpu.loadBinary(argv[1]);
        cpu.run();
        cpu.printModifiedMemory();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}