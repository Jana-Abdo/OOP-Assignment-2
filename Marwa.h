#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <cctype>
#include <exception>
#include <cstdint>
#include <sstream>
#include <limits>

using namespace std;

enum class Opcode {
    LOAD_MEM = 1,
    LOAD_VAL = 2,
    STORE = 3,
    MOVE = 4,
    ADD_INT = 5,
    ADD_FLOAT = 6,
    OR = 7,
    AND = 8,
    XOR = 9,
    ROTATE = 0xA,
    JUMP_EQ = 0xB,
    HALT = 0xC
};

enum class CpuState {
    IDLE,
    RUNNING,
    HALTED,
    ERROR
};

//////////////////// Vole Error ////////////////////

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
    AddressError(const string& msg = "Invalid address.");
};

//////////////////// Memory ////////////////////

class Memory {
private:
    uint8_t cells[256];

public:
    Memory();
    uint8_t read(uint8_t address);
    void write(uint8_t address, uint8_t value);
    void clear();
};

//////////////////// Register File ////////////////////

class RegisterFile {
private:
    uint8_t registers[16];

    static void isValidIndex(uint8_t index);

public:
    RegisterFile();
    uint8_t getValue(uint8_t reg);
    void setValue(uint8_t reg, uint8_t value);
    void clear();
};

//////////////////// Instruction ////////////////////

class Instruction {
private:
    Opcode op;
    uint8_t r, s, t, xy;

public:
    Instruction();
    Instruction(uint16_t word);

    Opcode getOpcode() const;
    uint8_t getR() const;
    uint8_t getS() const;
    uint8_t getT() const;
    uint8_t getXY() const;

    static Instruction parse(uint16_t word);
   
};

//////////////////// ALU ////////////////////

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

//////////////////// Program ////////////////////

class Program {
public:
    vector<uint16_t> instructions;
    uint8_t startAddress;

    Program();

    static Program loadFromFile(const string& fileName);
    static void validateStartAddress(uint8_t startAddress);
};

//////////////////// Screen ////////////////////

class Screen {
private:
    string output;

public:
    Screen();
    void write(uint8_t value);
    void clear();
    void displayOutput();
};

//////////////////// Vole Machine ////////////////////

class VoleMachine {
private:
    Memory memory;
    RegisterFile registers;
    uint8_t pc;
    ALU alu;
    Instruction instruction;
    Screen screen;
    CpuState state;

public:
    VoleMachine();

    bool step();
    void loadProgram(Program program);

    Memory getMemory();
    RegisterFile getRegisters();
    uint8_t getPC();
    Screen getScreen();
    CpuState getState();

    void reset();
    void editMemory(uint8_t address, uint8_t value);
    void editRegister(uint8_t reg, uint8_t value);
    void run();
};

//////////////////// UI ////////////////////

class UI {
private:
    VoleMachine& machine;

public:
    UI(VoleMachine& machine);

    void displayMenu();
    int getUserChoice();
    void displayState();
    string promptForInput(string prompt);
};

//////////////////// App Controller ////////////////////

class AppController {
private:
    VoleMachine machine;
    UI ui;

    void runMenuLoop();

public:
    AppController();
    void start();
};

