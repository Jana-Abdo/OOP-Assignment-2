#include "Voly_Machine"



// VoleError Implementation

VoleError::VoleError(const string& msg) {
    message = msg;
}

string VoleError::what() const {
    return message;
}

// AddressError Implementation

AddressError::AddressError()
    : VoleError("Invalid Memory Address") {
}

// Memory Implementation

Memory::Memory() {
    for (int i = 0; i < 256; i++) {
        cells[i] = 0;
    }
}

uint8_t Memory::read(uint8_t address) {
    return cells[address];
}

void Memory::write(uint8_t address, uint8_t value) {
    cells[address] = value;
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

void RegisterFile::isValidIndex(uint8_t index) {
    if (index >= 16) {
        throw AddressError();
    }
}

uint8_t RegisterFile::getValue(uint8_t reg) {
    isValidIndex(reg);
    return registers[reg];
}

void RegisterFile::setValue(uint8_t reg, uint8_t value) {
    isValidIndex(reg);
    registers[reg] = value;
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

