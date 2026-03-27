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
