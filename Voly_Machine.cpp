#include "Voly_Machine.h"

//////////////////// Vole Error ////////////////////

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


//////////////////// Memory ////////////////////

Memory::Memory() {
    clear();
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


//////////////////// Register File ////////////////////

RegisterFile::RegisterFile() {
    clear();
}

void RegisterFile::isValidIndex(uint8_t index) {
    if (index >= 16) {
        throw AddressError("Invalid register number.");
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


//////////////////// Program Loading ////////////////////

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

//////////////////// ALU ////////////////////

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

    return static_cast<uint8_t>((sign << 7) | (exponent << 4) | mantissa);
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

    return static_cast<uint8_t>((value >> count) | (value << (8 - count)));
}


//////////////////// Instruction ////////////////////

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

//////////////////// Screen ////////////////////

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


//////////////////// Vole Machine ////////////////////

VoleMachine::VoleMachine() : pc(0), state(CpuState::IDLE) {}

void VoleMachine::loadProgram(Program program) {

    reset();

    Program::validateStartAddress(program.startAddress);

    if (program.instructions.size() * 2 > 0xFF - program.startAddress) {
        throw ProgramFileError("Program is too large for memory.");
    }

    pc = program.startAddress;

    for (uint16_t word : program.instructions) {

        uint8_t high = static_cast<uint8_t>((word >> 8) & 0xFF);
        uint8_t low = static_cast<uint8_t>(word & 0xFF);

        memory.write(pc, high);
        memory.write(static_cast<uint8_t>(pc + 1), low);

        pc = static_cast<uint8_t>(pc + 2);
    }

    pc = program.startAddress;
    state = CpuState::RUNNING;
}

bool VoleMachine::step() {

    if (state == CpuState::IDLE || state == CpuState::HALTED) {
        return false;
    }

    try {

        uint8_t high = memory.read(pc);
        uint8_t low = memory.read(static_cast<uint8_t>(pc + 1));

        uint16_t word = static_cast<uint16_t>((high << 8) | low);

        instruction = Instruction::parse(word);

        uint8_t r = instruction.getR();
        uint8_t s = instruction.getS();
        uint8_t t = instruction.getT();
        uint8_t xy = instruction.getXY();

        pc = static_cast<uint8_t>(pc + 2);

        switch (instruction.getOpcode()) {

        case Opcode::LOAD_MEM:
            editRegister(r, memory.read(xy));
            break;

        case Opcode::LOAD_VAL:
            editRegister(r, xy);
            break;

        case Opcode::STORE: {
            uint8_t value = registers.getValue(r);

            editMemory(xy, value);

            if (xy == 0xFF) {
                screen.write(value);
            }
            break;
        }

        case Opcode::MOVE:
            editRegister(r, registers.getValue(s));
            break;

        case Opcode::ADD_INT:
            editRegister(r, alu.addInteger(
                registers.getValue(s), registers.getValue(t)));
            break;

        case Opcode::ADD_FLOAT:
            editRegister(r, alu.addFloatingPoint(
                registers.getValue(s), registers.getValue(t)));
            break;

        case Opcode::OR:
            editRegister(r, alu.bitwiseOr(
                registers.getValue(s), registers.getValue(t)));
            break;

        case Opcode::AND:
            editRegister(r, alu.bitwiseAnd(
                registers.getValue(s), registers.getValue(t)));
            break;

        case Opcode::XOR:
            editRegister(r, alu.bitwiseXor(
                registers.getValue(s), registers.getValue(t)));
            break;

        case Opcode::ROTATE:
            editRegister(r, alu.rotateRight(registers.getValue(r), t));
            break;

        case Opcode::JUMP_EQ:
            if (registers.getValue(0) == registers.getValue(r)) {
                pc = xy;
            }
            break;

        case Opcode::HALT:
            state = CpuState::HALTED;
            return false;
        }

        return true;
    }
    catch (...) {
        state = CpuState::ERROR;
        throw;
    }
}

Memory VoleMachine::getMemory() {
    return memory;
}

RegisterFile VoleMachine::getRegisters() {
    return registers;
}

uint8_t VoleMachine::getPC() {
    return pc;
}

Screen VoleMachine::getScreen() {
    return screen;
}

CpuState VoleMachine::getState() {
    return state;
}

void VoleMachine::reset() {

    memory.clear();
    registers.clear();
    screen.clear();

    pc = 0;
    instruction = Instruction();
    state = CpuState::IDLE;
}

void VoleMachine::editMemory(uint8_t address, uint8_t value) {
    memory.write(address, value);
}

void VoleMachine::editRegister(uint8_t reg, uint8_t value) {
    registers.setValue(reg, value);
}

void VoleMachine::run() {

    if (state == CpuState::IDLE || state == CpuState::HALTED) {
        return;
    }

    while (state == CpuState::RUNNING) {
        if (!step()) {
            break;
        }
    }
}


//////////////////// UI ////////////////////

UI::UI(VoleMachine& machine) : machine(machine) {}

void UI::displayMenu() {

    cout << "** Welcome to our VoleMachine **\n";
    cout << "Please choose one of the following choices: (Write the number only)\n";
    cout << "1- Load Program\n";
    cout << "2- Step\n";
    cout << "3- Run\n";
    cout << "4- Display State\n";
    cout << "5- Exit\n";
}

int UI::getUserChoice() {

    int input;

    cout << "Write the number chosen:\n";

    if (!(cin >> input)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return 0;
    }

    if (input < 1 || input > 5) {
        cout << "Please enter only a number from 1 to 5\n";
    }

    return input;
}

void UI::displayState() {

    cout << "___Memory State___\n";

    Memory mem = machine.getMemory();

    for (int i = 0; i < 256; i++) {

        cout << "cell " << i << "  "
             << static_cast<int>(mem.read(static_cast<uint8_t>(i))) << "    ";

        if ((i + 1) % 16 == 0) {
            cout << endl;
        }
    }

    cout << "___Registers State___\n";

    RegisterFile regs = machine.getRegisters();

    for (int j = 0; j < 16; j++) {
        cout << "R" << j << " : "
             << static_cast<int>(regs.getValue(static_cast<uint8_t>(j))) << endl;
    }

    cout << "___Screen output___\n";
    machine.getScreen().displayOutput();

    cout << "___Machine Status___\n";

    CpuState currentState = machine.getState();

    if (currentState == CpuState::RUNNING) {
        cout << "The machine is running now.\n";
    }
    else if (currentState == CpuState::HALTED) {
        cout << "The machine is stopped. It is halted.\n";
    }
    else if (currentState == CpuState::IDLE) {
        cout << "The machine is idle.\n";
    }
    else {
        cout << "The machine encountered an error.\n";
    }

    cout << "The operation will run is at address "
         << static_cast<int>(machine.getPC()) << "\n";
}

string UI::promptForInput(string prompt) {

    cout << prompt << endl;

    string input;
  
    getline(cin >> ws, input);
    return input;
}


//////////////////// App Controller ////////////////////

AppController::AppController() : machine(), ui(machine) {}

void AppController::runMenuLoop() {

    int userChoice = 0;

    while (userChoice != 5) {

        ui.displayMenu();
        userChoice = ui.getUserChoice();

        switch (userChoice) {

        case 1: {
            string filename = ui.promptForInput("Enter the program file name: ");

            try {
                Program p = Program::loadFromFile(filename);
                machine.loadProgram(p);
                cout << "Program loaded successfully.\n";
            }
            catch (const exception& e) {
                cout << "Error loading program: " << e.what() << "\n";
            }

            break;
        }

        case 2:
            try {
                machine.step();
                ui.displayState();
            }
            catch (const exception& e) {
                cout << "Machine error: " << e.what() << "\n";
            }
            break;

        case 3:
            try {
                machine.run();
                ui.displayState();
            }
            catch (const exception& e) {
                cout << "Machine error: " << e.what() << "\n";
            }
            break;

        case 4:
            ui.displayState();
            break;

        case 5:
            cout << "You exited the program.\n";
            break;

        default:
            cout << "Invalid choice please enter from 1 to 5.\n";
        }
    }
}

void AppController::start() {
    runMenuLoop();
}