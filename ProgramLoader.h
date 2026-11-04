#ifndef PROGRAMLOADER_H
#define PROGRAMLOADER_H

#include <string>
#include <vector>
#include <cstdint>

#include <Memory.h>

class ProgramLoader {
    private:
    Memory& memory:
    std::string lastError;

    bool validateStartAddress(int startAddess) const;

    bool valideateProgramBounds(
        int startAddress,
        int byteCount
    ) const;

    bool parseLine(
        const std::string& line,
        std::vector<uint8_t>& bytes
    );

    public:
    ProgramLoader(Memory& memory);

    bool loadProgram (
        const std::string& filename,
        int startAddress
    );

    std::string getLastError() const;
};

#endif