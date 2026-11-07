#include "Jana.h"
#include <cctype>

using namespace std;

// Errors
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


/////////////////////////////////////////////////
// Instruction

Instruction::Instruction(uint16_t word) : raw(word) {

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

bool Instruction::isValid() const {
    uint8_t opCodeVal = (raw & 0xF000) >> 12;

    return opCodeVal >= 1 && opCodeVal <= 0xC;
}


/////////////////////////////////////////////////
// ALU

uint8_t ALU::addInteger(uint8_t s, uint8_t t) {
    return static_cast<uint8_t>(s + t);
}

float ALU::byteToFloat(uint8_t b) {

    int sign = (b & 0x80) ? -1 : 1;
    int exponent = (b >> 4) & 0x07;
    int mantissa = b & 0x0F;

    return sign * (mantissa / 16.0f) * pow(2.0f, exponent - 4);
}

uint8_t ALU::floatToByte(float val) {

    if (val == 0) {
        return 0;
    }

    int sign = val < 0 ? 1 : 0;

    val = fabs(val);

    int exponent = 4;

    while (val >= 1 && exponent < 7) {
        val /= 2;
        exponent++;
    }

    while (val < 0.5 && exponent > 0) {
        val *= 2;
        exponent--;
    }

    int mantissa = static_cast<int>(val * 16);

    if (mantissa > 15) {
        mantissa = 15;
    }

    return (sign << 7) | (exponent << 4) | mantissa;
}

uint8_t ALU::addFloatingPoint(uint8_t s, uint8_t t) {

    float num1 = byteToFloat(s);
    float num2 = byteToFloat(t);

    return floatToByte(num1 + num2);
}

uint8_t ALU::bitwiseOr(uint8_t s, uint8_t t) {
    return s | t;
}

uint8_t ALU::bitwiseAnd(uint8_t s, uint8_t t) {
    return s & t;
}

uint8_t ALU::bitwiseXor(uint8_t s, uint8_t t) {
    return s ^ t;
}

uint8_t ALU::rotateRight(uint8_t value, uint8_t count) {

    count %= 8;

    if (count == 0) {
        return value;
    }

    return (value >> count) | (value << (8 - count));
}


/////////////////////////////////////////////////
// Program

namespace {

Program readProgram(const string& fileName) {

    ifstream file(fileName);

    if (!file.is_open()) {
        throw ProgramFileError("Cannot open program file.");
    }

    Program program;
    program.startAddress = 0;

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

}

void Program::validateStartAddress(uint8_t startAddress) {

    if (startAddress > 0xFC || startAddress % 2 != 0) {
        throw AddressError("Invalid start address.");
    }
}

void Program::validateProgram(const string& fileName) {
    readProgram(fileName);
}

Program Program::loadFromFile(const string& fileName) {
    return readProgram(fileName);
}