//Instruction 1 _ Load from Memory
void CPU::execLoadMem() {
    uint8_t r = ir.getR();
    uint8_t xy = ir.getXY();

    uint8_t value = memory.read(xy);

    registers.write(r, value);
}

//Instruction 2 _ Load Immediate
void CPU::execLoadValue() {
    uint8_t r = ir.getR();
    uint8_t value = ir.getXY();

    registers.write(r, value);
}

//Instruction 3 _ Store (whatever it is stored in memory "30XY" or desplayed on the screen "30FF")
void CPU::execStore() {
    uint8_t r = ir.getR();
    uint8_t xy = ir.getXY();

    uint8_t value = registers.read(r);

    if (xy == 0xFF) {
        screen.display(value);
    }
    else {
        memory.write(xy, value);
    }
}

//Instruction A _ Rotate Right
void CPU::execRotate() {
    uint8_t r = ir.getR();
    uint8_t count = ir.getT();
    
    uint8_t value = registers.read(r);
    uint8_t result = alu.rotateRight(value, count);

    registers.write(r, result);
}