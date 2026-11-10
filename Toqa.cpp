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
    cin >> input;

    return input;
}

// AppController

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

// VoleError
VoleError::VoleError(const string& msg) : message(msg) {}
const char* VoleError::what() const noexcept {
    return message.c_str();
}
