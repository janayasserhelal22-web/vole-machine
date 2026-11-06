

void CPU::execMove(){
    uint8_t s=registers.read(ir.getS());
    uint8_t t=ir.getT();
    registers.write( t,s);
}
//5RST s+tinto r
void CPU::execAddInt(){
   uint8_t x=registers.read(ir.getS());
   uint8_t y= registers.read(ir.getT());
   int r=ir.getR();
   uint8_t sum = alu.addTwosComplement(x,y);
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

bool CPU::execJump(){
  
    if(registers.read(ir.getR())==registers.read(0)){
        setPC(ir.getXY());
    }
   return true;
}
//c000

void CPU::execHalt(){
    halted=true;
}

