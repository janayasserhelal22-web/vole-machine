#include "Instruction.h"
#include "HexUtils.h"

Instruction::Instruction()
    : raw("0000"), opcode(0), r(0), s(0), t(0), xy(0)
{
}

Instruction Instruction::fromRaw (const std::string& raw) {
    Instruction instruction;

    if (raw.size() != 4 || !string_hex(raw)) {
        instruction.raw = raw;
        return instruction;
    }

    int high;
    int low;

    hex_to_byte(raw.substr(0, 2), high);
    hex_to_byte(raw.substr(2, 2), low);

    return fromBytes(
        static_cast<uint8_t>(high),
        static_cast<uint8_t>(low)
    );
}

Instruction Instruction::fromBytes(uint8_t high, uint8_t low) {
    Instruction instruction;

    instruction.raw = byte_to_hex(high) + byte_to_hex(low);

    instruction.opcode = (high >> 4) & 0x0F;
    instruction.r = high & 0x0F;

    instruction.s = (low >> 4) & 0x0F;
    instruction.t = low & 0x0F;

    instruction.xy = low;
    return instruction;
}

bool Instruction::isValid() const {
    switch (opcode) {
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xB:
            return true;
        case 0x4:
            return r == 0;
        case 0xA:
            return s ==0;
        case 0xC:
            return r == 0 && s == 0 && t == 0;

        default:
            return false;
    }
}

uint8_t Instruction::getOpcode() const {
    return opcode;
}

uint8_t Instruction::getR() const {
    return r;
}

uint8_t Instruction::getS() const {
    return s;
}

uint8_t Instruction::getT() const {
    return t;
}

uint8_t Instruction::getXY() const {
    return xy;
}

std::string Instruction::toString() const {
    return raw;
}
