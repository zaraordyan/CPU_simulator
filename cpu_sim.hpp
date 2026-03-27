//cpu_sim.hpp
#include <array>
#include <cstdint>

struct Bit {
    uint8_t value;

    Bit(uint8_t v = 0) : value(v ? 1 : 0) {}

    operator uint8_t() const { return value; }
};

using Byte = std::array<Bit, 8>;

struct AdderResult {
    Bit sum;
    Bit carry;
};

struct byteAdderResult {
    Byte sum;
    Bit carry;
};

struct AUResult {
    Byte result;
    Bit carry;
    Bit overflow;
};

struct Flags {
    Bit Z;
    Bit N;
    Bit C;
    Bit V;
};

struct ALUResult {
    Byte result;
    Flags flags;
};

enum class ALUOp {
    AND,
    OR,
    XOR,
    INV,
    ADD,
    SUB,
    INC,
    DEC
};

struct ConditionMask {
    Bit lt;
    Bit eq;
    Bit gt;
};