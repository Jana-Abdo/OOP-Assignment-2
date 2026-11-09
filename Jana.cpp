#include "Jana.h"
#include <cctype>

using namespace std;

//errors

VoleError::VoleError(const string& msg) : message(msg) {}

const char* VoleError::what() const noexcept {
    return message.c_str();
}

InvalidInstructionError::InvalidInstructionError(const string& msg)
    : VoleError(msg) {}

ProgramFileError::ProgramFileError(const string& msg)
    : VoleError(msg) {}

AddressError::AddressError(const string& msg)
    : VoleError(msg) {}


 // Instruction
Instruction::Instruction()
    :op(Opcode::HALT), r(0), s(0), t(0), xy(0) {}

Instruction::Instruction(uint16_t word) {

    uint8_t opCodeVal = (word & 0xF000) >> 12;

    r = (word & 0x0F00) >> 8;
    s = (word & 0x00F0) >> 4;
    t = word & 0x000F;
    xy = word & 0x00FF;

    if (opCodeVal < 1 || opCodeVal > 0xC) {
        throw InvalidInstructionError("Invalid opcode.");
    }

    op = static_cast<Opcode>(opCodeVal);
}

Opcode Instruction::getOpcode() const {
    return op;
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

Instruction Instruction::parse(uint16_t word) {
    return Instruction(word);
}


// Program

Program::Program() : startAddress(0) {}

void Program::validateStartAddress(uint8_t startAddress) {

    if (startAddress > 0xFC || startAddress % 2 != 0) {
        throw AddressError("Invalid start address.");
    }
}

Program Program::loadFromFile(const string& fileName) {

    ifstream file(fileName);

    if (!file.is_open()) {
        throw ProgramFileError("Cannot open program file.");
    }

    Program program;
    string line;
    string token;

    while (getline(file, line)) {

        size_t comment = line.find(';');

        if (comment != string::npos) {
            line = line.substr(0, comment);
        }

        stringstream ss(line);

        while (ss >> token) {

            if (token.length() != 4) {
                throw ProgramFileError("Invalid instruction format.");
            }

            for (char c : token) {
                if (!isxdigit(static_cast<unsigned char>(c))) {
                    throw ProgramFileError("Instruction must contain hexadecimal digits.");
                }
            }

            uint16_t value = static_cast<uint16_t>(stoul(token, nullptr, 16));

            try {
                Instruction::parse(value);
            }
            catch (const exception&) {
                throw ProgramFileError("Invalid instruction in program file.");
            }

            program.instructions.push_back(value);
        }
    }

    Program::validateStartAddress(program.startAddress);

    if (program.instructions.size() * 2 > 0xFF - program.startAddress) {
        throw ProgramFileError("Program is too large for memory.");
    }

    return program;
}

  
