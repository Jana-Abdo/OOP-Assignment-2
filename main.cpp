
#include "MyClasses.h"

// Memory Implementation

Memory::Memory() {
    for (int i = 0; i < 256; i++) {
        cells[i] = 0;
    }
}

void Memory::isValidIndex(int index) {
    if (index < 0 || index >= 256) {
        throw AddressError();
    }
}

void Memory::setCell(int index, uint8_t value) {
    isValidIndex(index);
    cells[index] = value;
}

uint8_t Memory::getCell(int index) {
    isValidIndex(index);
    return cells[index];
}

void Memory::clear() {
    for (int i = 0; i < 256; i++) {
        cells[i] = 0;
    }
}


// RegisterFile Implementation

RegisterFile::RegisterFile() {
    for (int i = 0; i < 16; i++) {
        registers[i] = 0;
    }
}

void RegisterFile::isValidIndex(int index) {
    if (index < 0 || index >= 16) {
        throw AddressError();
    }
}

void RegisterFile::setRegister(int index, uint8_t value) {
    isValidIndex(index);
    registers[index] = value;
}

uint8_t RegisterFile::getRegister(int index) {
    isValidIndex(index);
    return registers[index];
}

void RegisterFile::clear() {
    for (int i = 0; i < 16; i++) {
        registers[i] = 0;
    }
}


// Screen Implementation

Screen::Screen() {
    output = "";
}

void Screen::write(uint8_t value) {
    output += to_string(value);
}

void Screen::clear() {
    output = "";
}

void Screen::displayOutput() {
    cout << output << endl;
}
