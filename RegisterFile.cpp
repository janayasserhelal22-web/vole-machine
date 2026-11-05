#include "RegisterFile.h"
#include<sstream>
#include<iomanip>
using namespace std;
RegisterFile::RegisterFile(){
    clear();
}
uint8_t RegisterFile::read(uint8_t index )const{
    if(!isValidIndex(index))return 0;
    return regs[index];
}
void RegisterFile::write(uint8_t index,uint8_t value){
    if(!isValidIndex(index))return;
   regs[index]=value;
}
bool RegisterFile::isValidIndex(int index) const{
     return index>=0 && index<=15;

}
    void RegisterFile::clear(){
        for(int i=0;i<16;i++){
            regs[i]=0;
        }
    }
  string  RegisterFile::asString() const{
      ostringstream output;
      output<<hex << uppercase << setfill('0');
       for(int i=0;i<16;i++){
        output<<"R"<<std::setw(1)<<i<<":"<<setw(2)<<static_cast<int>(regs[i])<<"\n";
       }
       return output.str();
  }
