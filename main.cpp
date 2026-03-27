#include "cpu_sim.cpp"
#include <iostream>

void printByte(const Byte& b) {
    for (int i = 7; i >= 0; i--) {
        std::cout << int(b[i]);
    }
    std::cout << "\n";
}

int main() {
    Byte a = {1,1,1,0,0,0,1,0}; 
    Byte b = {1,0,1,0,0,1,0,0}; 
    Bit c = 0;

    Byte inca = inc(a);
    printByte(inca);

    Byte result = Bit8Adder(a, b, c);

    printByte(result);

    printByte(sub(a,b));
    return 0;
}