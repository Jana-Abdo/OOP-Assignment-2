#pragma once

#include <iostream>
#include <string>
#include <exception>

using namespace std;

class UI {
    private:
    VoleMachine &machine;

    public:
    UI(VoleMachine& machine);
    void displayMenu();
    int getUserChoice();
    void displayState();
    string promptForInput(string prompt);

};
//*******//*********//*******//************//*************//
class AppController{
    private:
    VoleMachine machine;
    UI ui;

    void runMenuLoop();

    public:
    AppController();
    void start();

};
//******//********//************//********//***********//
class VoleError : public exception
{
    protected:
    string message;

    public:
     explicit VoleError(const string& msg = "");
     const char* what() const noexcept override ;
};
