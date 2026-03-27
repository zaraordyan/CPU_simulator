#include "cpu_sim.cpp"
#include <iostream>

void printByte(const Byte& b) {
    for (int i = 7; i >= 0; i--) {
        std::cout << int(b[i]);
    }
    std::cout << "\n";
}

void printFlags(const Flags& f) {
    std::cout << " Z=" << int(f.Z)
              << " N=" << int(f.N)
              << " C=" << int(f.C)
              << " V=" << int(f.V);
}

void printALUResult(const ALUResult& r) {
    std::cout << "Result: ";
    printByte(r.result);
    std::cout << " |";
    printFlags(r.flags);
    std::cout << "\n";
}

int main() {
    Byte a = {1,1,1,0,0,0,1,0}; 
    Byte b = {1,0,1,0,0,1,1,0}; 
    // Bit c = 0;

    ALUResult sub = ALU(a, b, ALUOp::SUB);
    printALUResult(sub);

    ALUResult add = ALU(a, b, ALUOp::ADD);
    printALUResult(add);

    ALUResult inc = ALU(a, b, ALUOp::INC);
    printALUResult(inc);

    ALUResult dec = ALU(a, b, ALUOp::DEC);
    printALUResult(dec);

    ALUResult andd = ALU(a, b, ALUOp::AND);
    printALUResult(andd);

    ALUResult orr = ALU(a, b, ALUOp::OR);
    printALUResult(orr);

    ALUResult xorr = ALU(a, b, ALUOp::XOR);
    printALUResult(xorr);

    ALUResult nott = ALU(a, b, ALUOp::INV);
    printALUResult(nott);

    Bit cond = evalCondition(a, {0,0,1});
    std::cout << int(cond) << std::endl;

    // Byte result = Bit8Adder(a, b, c);

    // printByte(result);

    // printByte(sub(a,b));
    return 0;
}