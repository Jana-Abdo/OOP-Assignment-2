#pragma once
/**#pragma once
#include<iostream>
class print{
public:
    int x;
    //print();
    void func() ;


};*/

#ifndef _VOLY_H
#define _VOLY_H
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <cctype>

#include <exception>
#include <cstdint>
#include <sstream>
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
enum CpuState {
    IDLE,
    RUNNING,
    HALTED,
    ERROR,
};
class Program;
class exception;

//////////////////////////////////////vole error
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

/// /////////////////////memory

class Memory {
private:
    uint8_t cells[256];

public:
    Memory();
    uint8_t read(uint8_t address);
    void write(uint8_t address, uint8_t value);
    void clear();
};
////////////////registerfile declare////////////////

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
///////////////////////////instructoon//////////////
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
/////////////////////////////////alu///////////////////////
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
////////////////////////////volemachine///////////////////
class VoleMachine {
    Memory memory;  //memory.var method 
    RegisterFile registers;
    uint8_t pc;
    ALU alu;
    Instruction instruction;
    Screen screen;
    CpuState state;

public:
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
    //================================
  
      




        
   
        

};
/////////////////////program loading
class Program {
public:
    vector<uint16_t> instructions;
    uint8_t startAddress;
    
    //+bytes: uint8[]

    static Program loadFromFile(const string& fileName);
    static void validateProgram(const string& fileName);
    static void validateStartAddress(uint8_t startAddress);
};

///////////////////////////ui///////////////////////
class UI {
private:
    VoleMachine& machine;

public:
    UI(VoleMachine& machine);
    //UI(VoleMachine& m) : machine(m) {} extra
    void displayMenu();
    int getUserChoice();
    void displayState();
    string promptForInput(string prompt);

};



    


///////////////////////////screen///////////////////////

class Screen {
private:
    string output;

public:
    Screen();
    void write(uint8_t value);
    void clear();
    void displayOutput();
};
////////appcontroller
class AppController {
private:
    VoleMachine machine;
    UI ui;

    void runMenuLoop();

public:
    AppController();
    void start();

 
    /*machine();
    ui(machine);*/ //extras

    

    
    


};



#endif



























