#include "Toqa.h"
#include "vole.cpp"
#include"Jana.cpp"
#include"Ass.cpp"
#include <iostream>
#include <string>
#include <exception>

using namespace std;

class UI {
    private:
    VoleMachine &machine;
    public:

     UI(VoleMachine& m) : machine(m) {}

    void displayMenu(){
        cout<<"** Welcome to our VoleMachine **\n";
        cout<<" Please choose one of the following choices: (Write the number only) \n";
        cout<<" 1- Load Program\n";
        cout<<" 2- Step\n";
        cout<<" 3- Run\n";
        cout<<" 4- Display State\n";
        cout<<" 5- Exit\n";
    }
    //**//**//
    int getUserChoice(){
        int input;
        cout<<"Write the number chosen:\n";
        cin>> input;
        if (input != 1 && input != 2 && input != 3 && input != 4 && input != 5) {
            cout<<"Please enter only a number from 1 to 5\n";
        }
        return input;
    }
    //**//**//

    void displayState(){

        // Memory state display
         cout<<"___Memory State___\n";
         Memory mem = machine.getMemory();
         for(int i = 0 ; i < 256 ; i++){
            cout <<"cell"<< i << "  " << (int)mem.read(i) << "    " ;
            if ((i+1) % 16 == 0){
                cout << endl;
             }
         }

         // Register state display
         cout<<"___Registers State___\n";
         RegisterFile regfile = machine.getRegisters();
         for (int j = 0 ; j < 16 ; j++){
            cout<<"R"<<j<<" : "<< (int)regfile.getValue(j) <<endl;
         }

         //Screen() Display
         cout<<"___Screen output___\n";
         machine.getScreen().displayOutput();

        //State() Display
        cout<<"___Machine Status___\n";
         CpuState state = machine.getState();
        if (state == CpuState::RUNNING){
            cout<<"The machine is running now.\n";
        }
        else if (state == CpuState::HALTED){
            cout<<"The machine is stopped. It is halted.\n";
        }
        else if (state == CpuState::IDLE){
            cout<<"The machine is idle.\n";
        }
        else if (state == CpuState::ERROR){
            cout<<"The machine encountered an error.\n";
        }

        // PC display
        uint8_t pc = machine.getPC();
        cout<<"The operation will run is at address "<< (int)pc << "\n";

    }    
    
     string promptForInput(string prompt){
        cout << prompt << endl;
        string input;
        cin >> input;
        return input;
     }

};

class AppController{
    private:
    VoleMachine machine;
    UI ui;
    
    void runMenuLoop(){
        int UserChoice = 0 ;
        while (UserChoice != 5){
            ui.displayMenu();
            UserChoice = ui.getUserChoice();
            switch(UserChoice){
                case 1:{
                 string filename = ui.promptForInput("Enter the program file name: ");
                 try{
                    Program p = Program::loadFromFile(filename);
                    machine.loadProgram(p);
                 }
                 catch(const exception& except){
                     cout << "Error loading program: "<<except.what()<<"\n";
                 }
                 break;
                }
                case 2:{
                 machine.step();
                 ui.displayState();
                 break;
                }
                case 3:{
                 machine.run();
                 ui.displayState();
                 break;
                }
                case 4:{
                    ui.displayState();
                    break;
                }
                default:
                cout<<"Invalid choice please enter from 1 to 5.\n";
            }
            
        }
        if(UserChoice == 5){
            cout<<"You exited the program.\n";
        }
    }
    public:
    AppController():machine(),ui(machine){}
    void start(){
        runMenuLoop();
    }

};

class VoleError : public exception
{
    protected:
    string message = " ";
    public:
     explicit VoleError(const string& msg = ""){
        message = msg; 
     }

     const char* what() const noexcept override {
        return message.c_str();
    }
};
