//ALU.cpp

#include "ALU.h"
#include <cmath)
using namespace std;

static double decodeFloat(uint8_t sum){
    int sign = (sum>>7) &1;
    int exp =((sum>>4)&7)-4;
    int mant= sum & 0x0F;

    double m = mant /16.0;
    double value = m * pow(2.0,exp);
    return sign? -1*value : value ;

}

static uint8_t encodeFloat(double x){
    if(x==0.0) return 0;

    int sign=0;
    if(x<0){
        sign =1; 
        x=-x;
    }

    int exp=0;
    while(x<0.5){
        exp--;
        x*=2.0;
    }
    while(x>=1.0){
        exp++;
        x/=2.0;
    }

    int mant = static_cast<int>(x*16.0);

    int e =exp+4;
    if(e>7){
        e=7;
        mant=15;
    }
    if(e<0) return 0;

    return static_cast<uint8_t>((sign<<7)|(e<<4)|(mant & 0x0F));
}

uint8_t ALU::addFloat(uint8_t a, uint8_t b) {
    return encodeFloat(decodeFloat(a) + decodeFloat(b));
}
uint8_t ALU::addTwosComplement(uint8_t a, uint8_t b){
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
