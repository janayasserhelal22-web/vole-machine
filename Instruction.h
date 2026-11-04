#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <cstdint>
#include <string>

class Instruction {
    private:
    std ::string raw;

    uint8_t opcode;
    uint8_t r;
    uint8_t s;
    uint8_t t;
    uint8_t xy;
    
    public:
    Instruction();

    static Instruction fromRaw(const std::string& raw);
    static Instruction fromBytes(uint8_t high, uint8_t low);

    bool isValid() const;

    uint8_t getOpcode() const;
    uint8_t getR() const;
    uint8_t getS() const;
    uint8_t getT() const;
    uint8_t getXY() const;

    std::string toString() const;
};

#endif