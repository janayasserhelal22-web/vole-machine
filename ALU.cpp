//ALU.cpp

#include "ALU.h"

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
