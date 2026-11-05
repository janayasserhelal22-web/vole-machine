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

void CPU::execMove(){
    uint8_t r=registers.read(ir.getR());
    uint8_t s=ir.getS();
    registers.write( S, r);
}
//5RST s+tinto r

void CPU::execAddInt(){
   uint8_t x=registers.read(ir.getS());
   uint8_t y= registers.read(ir.getT());
   int r=ir.getR();
   uint8_t sum = x+y;
   registers.write(r,sum) ;

}

//6RST  
void CPU::execAddFloat(){
    uint8_t s=registers.read(ir.getS());
    uint8_t t= registers.read(ir.getT());
    uint8_t r=ir.getR();
    uint8_t result=alu.addFloat(s,t);;
    registers.write(r,result);

}

//BRXY r=r0 xy
void CPU::execJump(){
  
    if(registers.read(ir.getR())==registers.read(0)){
        setPC(ir.getXY());
    }
   
}

//c000
void CPU::execHalt(){
    halted=1;
}