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


