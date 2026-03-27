//cpu_sim.cpp
#include "cpu_sim.hpp"

//logic gates //////////
Bit NAND(Bit a, Bit b) {
    return !(a & b);
}

Bit NOT(Bit a) {
    return NAND(a, a);
}

Bit AND(Bit a, Bit b) {
    return NOT(NAND(a, b));
}

Bit OR(Bit a, Bit b) {
    return NAND(NOT(a), NOT(b));
}

Bit XOR(Bit a, Bit b) {
    return AND(OR(a, b), NOT(AND(a, b)));
}
// Direct logic gates 
Bit NOT_direct(Bit a) {
    return a ? 0 : 1;
}

Bit AND_direct(Bit a, Bit b) {
    return a & b;
}

Bit OR_direct(Bit a, Bit b) {
    return a | b;
}

Bit XOR_direct(Bit a, Bit b) {
    return a ^ b;
}

// Half adder ///////////
AdderResult halfAdder(Bit a, Bit b) {
    AdderResult r;
    r.sum = XOR(a, b);
    r.carry = AND(a, b);
    return r;
}

// Full adder ///////////
AdderResult fullAdder(Bit a, Bit b, Bit carry){
    AdderResult s1 = halfAdder(a, b);
    AdderResult s2 = halfAdder (s1.sum, carry);

    AdderResult r;
    r.sum = s2.sum;
    r.carry = OR(s1.carry, s2.carry);
    return r;
}

Byte Bit8Adder(const Byte& a, const Byte& b, const Bit& c) {
    Bit carry = c;
    Byte sum{};

    for (int i = 0; i < 8; i++) {
        auto r = fullAdder(a[i], b[i], carry);
        sum[i] = r.sum;
        carry = r.carry;
    }
    return sum;
}

Byte NOT(const Byte& b) {
    Byte r;
    for (int i = 0; i < 8; i++) {
        r[i] = b[i] ? 0 : 1;
    }
    return r;
}

Byte inc(const Byte& a) {
    Bit one = 0;
    Byte zero = {1,0,0,0,0,0,0,0};
    return Bit8Adder(a, zero, one);
}

Byte sub(const Byte& a, const Byte& b) {
    Byte negB = NOT(b); // ~B 
    Bit c = 1;
    return Bit8Adder(a, negB, c);
}

Bit isZero(const Byte& a) {
    Bit result = 1;

    for (int i = 0; i < 8; i++) {
        result = result & (a[i] == 0);
    }

    return result;
}

Bit isLessThanZero(const Byte& a) {
    return a[7]; // MSB
}
