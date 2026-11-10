/**#include "voly.h"
using namespace std;
void print::func() {
    cout << x;


}*/

#include"voly.h"
#include<cstdlib>
using namespace std;
////////////vole error 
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

///////////////////////////////////memory///////////////////////////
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
    // cout << int(cells[address]);
    for (int z = 0; z < 256; z++) {
        cells[z] = z;
        cout << int(cells[z]);

    }


}
void Memory::clear() {
    for (int i = 0; i < 256; i++) {
        cells[i] = 0;
    }
}
////////////////////////register file implemetation//////////////////////
RegisterFile::RegisterFile() {
    for (int i = 0; i < 16; i++) {
        registers[i] = 0;
    }
}

void RegisterFile::isValidIndex(uint8_t index) {
    if (index >= 16) {
        //throw AddressError();
    }
}

uint8_t RegisterFile::getValue(uint8_t reg) {
    isValidIndex(reg);
    registers[15] = 15;
    cout << int(registers[15]);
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
///////////////////////////////program loading///////////////////////////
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
////////////////////////////////////////alu//////////////////////////////////////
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
/////////////////////////////////////////instruction//////////////////////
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

////////////////////////////////////////volemachine//////////////////////////////
/*void VoleMachine::loadProgram(Program program) {
    pc = Program.startAddress;
    uint8_t low = Program.instructions[0] & 0xFF;
    uint8_t high = (Program.instructions[0] >> 8) & 0xFF;
    memory.write(pc, low);
    memory.write(pc + 1, high)

    uint16_t word2 = (high << 8) | low;
    Instruction::parse(word);

}*/

void VoleMachine::editMemory(uint8_t address, uint8_t value) {
    memory.write(address, value);

}
void VoleMachine::editRegister(uint8_t reg, uint8_t value) {
    registers.setValue(address, value);

}





void VoleMachine::loadProgram(Program program){
    pc = Program.startAddress;
    for (int h =0;h< Program.instructions.size();h++) {
        uint8_t low = Program.instructions[h] & 0xFF;
        uint8_t high = (Program.instructions[h] >> 8) & 0xFF;
        memory.write(pc, low);
        memory.write(pc + 1, high);
    }
    uint16_t word2 = (high << 8) | low;
    Instruction::parse(word);
    pc += 2;
}

bool VoleMachine::step(Program.startAddress){
    //memory.write(program.bytes);
   // startAddress = 
    //pc = startAddress;
    //loadProgram(program);
    memory.read(pc);
    memory.read(pc+1);

    parse(word2);
    //here wady instruction in start address to instruction classs
    if (instruction.getOpcode() == 0x1) {
        //r registers[reg] = *xy num in xy address
        registers.editRegister(r, memory.read(*xy));  // law mshtaghlsh khleha getvalue xy, passing params to memory and register RegisterFile::
        //should the pc increase by one 
    }
    else if (instruction.getOpcode() == 0x2) {
        registers.setValue(getR(), getXY());
            //registers[*r] = xy;

    }
    else if (instruction.getOpcode() == 3) { //extra screen 0FF
        memory.editRegister(getXY(), registers.getValue(getR());
        // memory[*xy] = registers[r];
    }
    else if (instruction.getOpcode() == 4) {
        registers.editRegister(getS()) = registers.getValue(getS());
        // registers[s] = registers[r];

    }
    else if (instruction.getOpcode() == 5) {
        // registers[r] = *s + *t;   /// alu
        editRegister(getR(), alu.addInteger(s, t));
    }
    else if (instruction.getOpcode() == 6) {
        editRegister(getR(), alu.addFloatingPoint(s, t));
        // registers[r] = float(*s + *t); // alu
    }
    else if (instruction.getOpcode() == 7) {  //alu
        alu.bitwiseOr(s, t);

    }
    else if (instruction.getOpcode() == 8) {
        alu.bitwiseAnd(s, t);
        //alu
    }
    else if (instruction.getOpcode() == 9) {
        alu.bitwiseXor(s, t);
    }
    else if (instruction.getOpcode() == 0xA) {
        alu.rotateRight(value, count)

    }
    else if (instruction.getOpcode() == 0xB) {
        if(registers[0] ==registers[getR()]) {
            pc = getXY();
        
        
        }
   else if (instruction.getOpcode() == 0xC) {
        exit(0);
    }
}
void run(){
    for (int d =0;d< Program.instructions.size();d++) {
        memory.read(pc+d);
        memory.read(pc + d+1);
        parse(word2);
        
        //here wady instruction in start address to instruction classs
        if (instruction.getOpcode() == 0x1) {
            //r registers[reg] = *xy num in xy address
            registers.editRegister(*r, memory.read(*xy));  // law mshtaghlsh khleha getvalue xy, passing params to memory and register RegisterFile::
            //should the pc increase by one 
        }
        else if (instruction.getOpcode() == 0x2) {
            registers.editRegister(getR(), getXY());
            //registers[*r] = xy;

        }
        else if (instruction.getOpcode() == 3) { //extra screen 0FF
            memory.editMemory(getXY(), registers.getValue(getR());
            // memory[*xy] = registers[r];
        }
        else if (instruction.getOpcode() == 4) {
            registers.editRegister(getS()) = registers.getValue(getS());
            // registers[s] = registers[r];

        }
        else if (instruction.getOpcode() == 5) {
            // registers[r] = *s + *t;   /// alu
            editRegister(getR(), alu.addInteger(s, t));
        }
        else if (instruction.getOpcode() == 6) {
            editRegister(get(R), alu.addFloatingPoint(s, t));
            // registers[r] = float(*s + *t); // alu
        }
        else if (instruction.getOpcode() == 7) {  //alu
            alu.bitwiseOr(s, t);

        }
        else if (instruction.getOpcode() == 8) {
            alu.bitwiseAnd(s, t);
            //alu
        }
        else if (instruction.getOpcode() == 9) {
            alu.bitwiseXor(s, t);
        }
        else if (instruction.getOpcode() == 0xA) {
            alu.rotateRight(value, count)

        }
        else if (instruction.getOpcode() == 0xB) {
            if (registers[0] == registers[getR()]) {
                pc = getXY();


            }
            else if (instruction.getOpcode() == 0xC) {
                exit(0);
            }






}


}







    ///////////////////UI
    
        void UI::displayMenu() {
            cout << "** Welcome to our VoleMachine **\n";
            cout << " Please choose one of the following choices: (Write the number only) \n";
            cout << " 1- Load Program\n";
            cout << " 2- Step\n";
            cout << " 3- Run\n";
            cout << " 4- Display State\n";
            cout << " 5- Exit\n";
        }
        //**//**//
        int UI::getUserChoice() {
            int input;
            cout << "Write the number chosen:\n";
            cin >> input;
            if (input != 1 && input != 2 && input != 3 && input != 4 && input != 5) {
                cout << "Please enter only a number from 1 to 5\n";
            }
            return input;
        }
        //**//**//

        void UI::displayState() {

            // Memory state display
            cout << "___Memory State___\n";
            Memory mem = machine.getMemory();
            for (int i = 0; i < 256; i++) {
                cout << "cell" << i << "  " << (int)mem.read(i) << "    ";
                if ((i + 1) % 16 == 0) {
                    cout << endl;
                }
            }

            // Register state display
            cout << "___Registers State___\n";
            RegisterFile regfile = machine.getRegisters();
            for (int j = 0; j < 16; j++) {
                cout << "R" << j << " : " << (int)regfile.getValue(j) << endl;
            }

            //Screen() Display
            cout << "___Screen output___\n";
            machine.getScreen().displayOutput();

            //State() Display
            cout << "___Machine Status___\n";
            CpuState state = machine.getState();
            if (state == CpuState::RUNNING) {
                cout << "The machine is running now.\n";
            }
            else if (state == CpuState::HALTED) {
                cout << "The machine is stopped. It is halted.\n";
            }
            else if (state == CpuState::IDLE) {
                cout << "The machine is idle.\n";
            }
            else if (state == CpuState::ERROR) {
                cout << "The machine encountered an error.\n";
            }

            // PC display
            uint8_t pc = machine.getPC();
            cout << "The operation will run is at address " << (int)pc << "\n";

        }

        string UI::promptForInput(string prompt) {
            cout << prompt << endl;
            string input;
            cin >> input;
            return input;
        }

    

//////////////////////////screen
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
///////////////////////appcontroller
    
        void AppController::runMenuLoop() {
            int UserChoice = 0;
            while (UserChoice != 5) {
                ui.displayMenu();
                UserChoice = ui.getUserChoice();
                switch (UserChoice) {
                case 1: {
                    string filename = ui.promptForInput("Enter the program file name: ");
                    try {
                        Program p = Program::loadFromFile(filename);
                        machine.loadProgram(p);
                    }
                    catch (const exception& except) {
                        cout << "Error loading program: " << except.what() << "\n";
                    }
                    break;
                }
                case 2: {
                    machine.step();
                    ui.displayState();
                    break;
                }
                case 3: {
                    machine.run();
                    ui.displayState();
                    break;
                }
                case 4: {
                    ui.displayState();
                    break;
                }
                default:
                    cout << "Invalid choice please enter from 1 to 5.\n";
                }

            }
            if (UserChoice == 5) {
                cout << "You exited the program.\n";
            }
        }
        void AppController::start() {
            ui.displayMenu();
            ui.getUserChoice();
            runMenuLoop();
            

           


        };
