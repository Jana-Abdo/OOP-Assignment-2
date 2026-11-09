#include "Toqa.h"
#include <iostream>
#include <string>
#include <exception>

using namespace std;

// UI 
UI::UI(VoleMachine& machine) : machine(machine) {}

void UI::displayMenu() {
    cout << "** Welcome to our VoleMachine **\n";
    cout << " Please choose one of the following choices: (Write the number only) \n";
    cout << " 1- Load Program\n";
    cout << " 2- Step\n";
    cout << " 3- Run\n";
    cout << " 4- Display State\n";
    cout << " 5- Exit\n";
}

int UI::getUserChoice() {
    int input;
    cout << "Write the number chosen:\n";
    cin >> input;

    if (input != 1 && input != 2 && input != 3 && input != 4 && input != 5) {
        cout << "Please enter only a number from 1 to 5\n";
    }

    return input;
}

void UI::displayState() {
    cout << "___Memory State___\n";
    Memory mem = machine.getMemory();

    for (int i = 0; i < 256; i++) {
        cout << "cell" << i << "  " << static_cast<int>(mem.read(static_cast<uint8_t>(i))) << "    ";

        if ((i + 1) % 16 == 0) {
            cout << endl;
        }
    }

    cout << "___Registers State___\n";
    RegisterFile regfile = machine.getRegisters();

    for (int j = 0; j < 16; j++) {
        cout << "R" << j << " : " << static_cast<int>(regfile.getValue(static_cast<uint8_t>(j))) << endl;
    }

    cout << "___Screen output___\n";
    machine.getScreen().displayOutput();

    cout << "___Machine Status___\n";
    CpuState state = machine.getState();

    if (state == CpuState::RUNNING) {
        cout << "The machine is running now.\n";
    } else if (state == CpuState::HALTED) {
        cout << "The machine is stopped. It is halted.\n";
    } else if (state == CpuState::IDLE) {
        cout << "The machine is idle.\n";
    } else if (state == CpuState::ERROR) {
        cout << "The machine encountered an error.\n";
    }

    uint8_t pc = machine.getPC();
    cout << "The operation will run is at address " << static_cast<int>(pc) << "\n";
}

string UI::promptForInput(string prompt) {
    cout << prompt << endl;
    string input;
    cin >> input;
    return input;
}

// AppController

AppController::AppController() : machine(), ui(machine) {}

void AppController::start() {
    runMenuLoop();
}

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
            }
            catch (const exception& except) {
                cout << "Error loading program: " << except.what() << "\n";
            }
            break;
        }
        case 2:
            machine.step();
            ui.displayState();
            break;

        case 3:
            machine.run();
            ui.displayState();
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

// VoleError
VoleError::VoleError(const string& msg) : message(msg) {}
const char* VoleError::what() const noexcept {
    return message.c_str();
}
