#include "ProgramLoader.h"

#include "Instruction.h"
#include "HexUtils.h"

#include <fstream>
#include <cctype>

ProgramLoader::ProgramLoader(Memory& memory)
    : memory(memory), lastError("")
{
}

bool ProgramLoader::validateStartAddress(int startAddress) const {
    if (startAddress < 0 || startAddress > 0xFD) {
        return false;
    }

    if (startAddress % 2 != 0) {
        return false;
    }

    return true;
}

bool ProgramLoader::validateProgramBounds(
    int startAddress, int byteCount
) const
{
    if (byteCount <= 0) {
        return false;
    }
    if (!validateStartAddress(startAddress)) {
        return false;
    }

    int endAddress = startAddress + byteCount;
    if (endAddress > 0xFE) {
        return false;
    }

    return true;
}

bool ProgramLoader::parseLine(
    const std::string& line, std::vector<uint8_t>& bytes
)
{
    std::string instructionPart = line;
    std::size_t commentPosition = instructionPart.find(';');

    if(commentPosition != std::string::npos){
        instructionPart = instructionPart.substr(0, commentPosition);
    }
    
    std::string cleanInstruction = "";
    for (int i = 0; i < static_cast<int>(instructionPart.size()); i++) {
        if (!std::isspace(static_cast<unsigned char>(instructionPart[i]))) {
            cleanInstruction += instructionPart[i];
        }
    }

    if (cleanInstruction.empty()) {
        return true;
    }

    if (cleanInstruction.size() != 4) {
        lastError = "Invalid instruction length.";
        return false;
    }

    if (!string_hex(cleanInstruction)) {
        lastError = "Invalid hexadecimal characters.";
        return false;
    }

    Instruction instruction = Instruction::fromRaw(cleanInstruction);

    if (!instruction.isValid()) {
        lastError = "Invalid Vole Machine instruction.";
        return false;
    }

    int highByte;
    int lowByte;

    if (!hex_to_byte(cleanInstruction.substr(0, 2), highByte)) {
        lastError = "Cannot convert the first byte.";
        return false;
    }

    if (!hex_to_byte(cleanInstruction.substr(2, 2), lowByte)) {
        lastError = "Cannot convert the second byte.";
        return false;
    }

    bytes.push_back(static_cast<uint8_t>(highByte));
    bytes.push_back(static_cast<uint8_t>(lowByte));
    return true;
}

bool ProgramLoader::loadProgram(
    const std::string& filename, int startAddress
)
{
    lastError = "";
    if (!validateStartAddress(startAddress)) {
        lastError = "Invalid start address. it must be even and from 00 to FD.";
        return false;
    }

    std::ifstream file(filename);

    if (!file.is_open()) {
        lastError = "Cannot open program file.";
        return false;
    }

    std::vector<uint8_t>programBytes;

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;

        if (!parseLine(line, programBytes)) {
            lastError += " At line " + std::to_string(lineNumber) + ".";
            return false;
        }
    }
    if (file.bad()) {
        lastError = "Error while reading the program file.";
        return false;
    }

    if (programBytes.empty()) {
        lastError = "Program file is empty.";
        return false;
    }

    int byteCount = static_cast<int>(programBytes.size());
    if (!validateProgramBounds(startAddress, byteCount)){
        lastError = "Program exceeds the allowed memory area.";
        return false;
    }

    if (!memory.loadBytes(
        static_cast<uint8_t>(startAddress), programBytes
    ))
    {
        lastError = "Failed to load program into memory.";
        return false;
    }

    return true;
}

std::string ProgramLoader::getLastError() const {
    return lastError;
}

