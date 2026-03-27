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
        result = AND(result, NOT(a[i]));
    }

    return result;
}

Bit isLessThanZero(const Byte& a) {
    return a[7]; // MSB
}

AUResult ArithmeticUnit(const Byte& a, const Byte& b, ALUOp op) {
    Byte b_mod{};
    Bit carryIn = 0;

    switch (op) {
        case ALUOp::ADD:
            b_mod = b;
            carryIn = 0;
            break;

        case ALUOp::SUB:
            b_mod = NOT(b);
            carryIn = 1;
            break;

        case ALUOp::INC:
            b_mod = Byte{0,0,0,0,0,0,0,0};
            carryIn = 1;
            break;

        case ALUOp::DEC:
            b_mod = Byte{1,0,0,0,0,0,0,0};
            b_mod = NOT(b_mod);
            carryIn = 1;
            break;

        default:
            break;
    }

    Bit carry = carryIn;
    Byte res{};

    Bit carryIntoMSB = 0;
    Bit carryOutMSB = 0;

    for (int i = 0; i < 8; i++) {
        auto r = fullAdder(a[i], b_mod[i], carry);
        res[i] = r.sum;
        carry = r.carry;

        if (i == 6) carryIntoMSB = carry;
        if (i == 7) carryOutMSB = carry;
    }

    AUResult out;
    out.result = res;
    out.carry = carryOutMSB;
    out.overflow = Bit(carryIntoMSB ^ carryOutMSB);

    return out;
}

Byte LogicUnit(const Byte& a, const Byte& b, ALUOp op) {
    Byte r{};

    for (int i = 0; i < 8; i++) {
        switch (op) {
            case ALUOp::AND: r[i] = a[i] & b[i]; break;
            case ALUOp::OR:  r[i] = a[i] | b[i]; break;
            case ALUOp::XOR: r[i] = a[i] ^ b[i]; break;
            case ALUOp::INV: r[i] = a[i] ? 0 : 1; break;
            default: r[i] = 0;
        }
    }

    return r;
}

ALUResult ALU(const Byte& a, const Byte& b, ALUOp op) {
    ALUResult out;

    // Run both units
    AUResult au = ArithmeticUnit(a, b, op);
    Byte lu = LogicUnit(a, b, op);

    // Select result (MUX)
    switch (op) {

        case ALUOp::ADD:
        case ALUOp::SUB:
        case ALUOp::INC:
        case ALUOp::DEC:
            out.result = au.result;
            out.flags.C = au.carry;
            out.flags.V = au.overflow;
            break;

        case ALUOp::AND:
        case ALUOp::OR:
        case ALUOp::XOR:
        case ALUOp::INV:
            out.result = lu;
            out.flags.C = 0;
            out.flags.V = 0;
            break;
    }

    out.flags.Z = isZero(out.result);
    out.flags.N = out.result[7];

    return out;
}

Bit evalCondition(const Byte& x, const ConditionMask& cond) {
    Bit result = 0;
    ConditionMask f;

    f.lt = x[7]; 
    
    f.eq = 1;
    for (int i = 0; i < 8; i++) {
        if (x[i] != 0) {
            f.eq = 0;
            break;
        }
    }

    f.gt = AND(NOT(f.lt), NOT(f.eq));

    result = OR(result, AND(cond.lt, f.lt));
    result = OR(result, AND(cond.eq, f.eq));
    result = OR(result, AND(cond.gt, f.gt));

    return result;
}
