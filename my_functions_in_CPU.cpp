void CPU::execOr() {
    uint8_t s = registers.read(ir.getS());
    uint8_t t = registers.read(ir.getT());
    registers.write(ir.getR(), alu.bitOR(s, t));
}

void CPU::execAnd() {
    uint8_t s = registers.read(ir.getS());
    uint8_t t = registers.read(ir.getT());
    registers.write(ir.getR(), alu.bitAnd(s, t));
}

void CPU::execXor() {
    uint8_t s = registers.read(ir.getS());
    uint8_t t = registers.read(ir.getT());
    registers.write(ir.getR(), alu.bitXor(s, t));
}