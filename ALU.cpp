//ALU.cpp

#include "ALU.h"
#include <cmath)

static double decodeFloat(uint8_t v) {
    int sign = (v >> 7) & 1;
    int exp  = ((v >> 4) & 7) - 4;
    int mant = v & 0x0F;

    // mantissa bits: 0.mmmm in binary
    double m = mant / 16.0;
    double value = m * std::pow(2.0, exp);
    return sign ? -value : value;
}

static uint8_t encodeFloat(double x) {
    if (x == 0.0) return 0;

    int sign = 0;
    if (x < 0) { sign = 1; x = -x; }

    // normalize so that 0.5 <= x < 1, tracking the exponent
    int exp = 0;
    while (x >= 1.0) { x /= 2.0; exp++; }
    while (x < 0.5)  { x *= 2.0; exp--; }

    // 4-bit mantissa, truncated
    int mant = static_cast<int>(x * 16.0);   // 8..15

    int e = exp + 4;
    if (e > 7) { e = 7; mant = 15; }   // overflow: clamp to the largest value
    if (e < 0) return 0;               // underflow: becomes zero

    return static_cast<uint8_t>((sign << 7) | (e << 4) | (mant & 0x0F));
}

uint8_t ALU::addFloat(uint8_t a, uint8_t b) {
    return encodeFloat(decodeFloat(a) + decodeFloat(b));
}
uint8_t ALU::addTowsComplement(uint8_t a, uint8_t b){
    return static_cast <uint8_t> (a+b);
}
uint8_t ALU::bitOR(uint8_t a,uint8_t b){

return static_cast<uint8_t>(a|b);

}

uint8_t ALU::bitAnd(uint8_t a,uint8_t b){

return static_cast<uint8_t>(a & b);

}

uint8_t ALU::bitXor(uint8_t a,uint8_t b){

return static_cast<uint8_t>(a ^ b);

}

uint8_t ALU::rotateRight(uint8_t a, uint8_t b)
{
    b = b % 8;

    if (b == 0)
    {
        return a;
    }

    return static_cast<uint8_t>((a >> b) | (a << (8 - b)));
}
