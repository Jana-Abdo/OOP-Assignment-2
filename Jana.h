#ifndef JANA_H
#define JANA_H

#include <iostream>
#include <string>
#include <exception>
#include <vector>
#include <cstdint>
#include <cmath>
#include <fstream>
#include <sstream>

using namespace std;

// Errors
class VoleError : public exception {
protected:
    string message;

public:
    VoleError(const string& msg);
    const char* what() const noexcept override;
};

class InvalidInstructionError : public VoleError {
public:
    InvalidInstructionError(const string& msg);
};

class ProgramFileError : public VoleError {
public:
    ProgramFileError(const string& msg);
};

class AddressError : public VoleError {
public:
    AddressError(const string& msg);
};

/////////////////////////////////////////////////
// Opcode
enum class Opcode {
    LOAD_MEM = 0x1,
    LOAD_VAL = 0x2,
    STORE = 0x3,
    MOVE = 0x4,
    ADD_INT = 0x5,
    ADD_FLOAT = 0x6,
    OR = 0x7,
    AND = 0x8,
    XOR = 0x9,
    ROTATE = 0xA,
    JUMP_EQ = 0xB,
    HALT = 0xC
};

/////////////////////////////////////////////////
// Instruction
class Instruction {
private:
    uint16_t raw;
    Opcode op;
    uint8_t r, s, t, xy;

public:
    Instruction(uint16_t word);

    Opcode getOpcode() const;
    uint8_t getR() const;
    uint8_t getS() const;
    uint8_t getT() const;
    uint8_t getXY() const;

    static Instruction parse(uint16_t word);
    bool isValid() const;
};

/////////////////////////////////////////////////
// ALU
class ALU {
private:
    uint8_t floatToByte(float val);
    float byteToFloat(uint8_t b);

public:
    uint8_t addInteger(uint8_t s, uint8_t t);
    uint8_t addFloatingPoint(uint8_t s, uint8_t t);

    uint8_t bitwiseOr(uint8_t s, uint8_t t);
    uint8_t bitwiseAnd(uint8_t s, uint8_t t);
    uint8_t bitwiseXor(uint8_t s, uint8_t t);

    uint8_t rotateRight(uint8_t value, uint8_t count);
};

/////////////////////////////////////////////////
// Program
struct Program {
    vector<uint16_t> instructions;
    uint8_t startAddress;

    static Program loadFromFile(const string& fileName);
    static void validateProgram(const string& fileName);
    static void validateStartAddress(uint8_t startAddress);
};

#endif