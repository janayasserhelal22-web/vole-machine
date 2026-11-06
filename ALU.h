//ALU.h


#ifndef ALU_H
#define ALU_H

#include <cstdint>

class ALU{

    public:

 uint8_t addTwosComplement(uint8_t a,uint8_t b) ;

 uint8_t addFloat(uint8_t a,uint8_t b) ;

 uint8_t bitOR(uint8_t a,uint8_t b) ;

 uint8_t bitAnd(uint8_t a,uint8_t b) ;

uint8_t bitXor(uint8_t a,uint8_t b) ;

uint8_t rotateRight(uint8_t a,uint8_t b) ;
};

#endif


