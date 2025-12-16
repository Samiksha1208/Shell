#include<iostream>
#include<termios.h>
#include<unistd.h>
#include<string.h>
#include<string>
#include "header.h"
using namespace std;

// start the function userInput() which reads the user’s typed line and returns it as a string. This function handles TAB, arrows, backspace, Enter, Ctrl-D, etc
string userInput()
{
    // counts how many times the user pressed TAB in a row. Used to decide whether to list all completions (double-TAB) or just insert a common prefix
    int tabInsertCount = 0;
    // remembers what the last autocomplete result was so we can reset tabInsertCount if the input changed
    string previousTabString = "";
    // this is the string we build from characters the user types. At the end we return
    string output = "";
    // stores the original text before the user used Up/Down history navigation; used to restore their draft if they press Down past newest history
    string orginalInputWithoutUpAndDown = output;

    // holds the latest raw character read from keyboard (one char at a time).
    char input;
    // arrowKeys is a tiny char array used to store the two-character sequence that follows the ESC when arrow keys are pressed. The array is made 3 bytes long to hold two chars + a terminating '\0' so it can be used with strcmp
    // arrowKeys: [ c1 , c2 , '\0' ]
    char arrowKeys[3];

    // create two boxes to hold terminal settings: oldt (we’ll save original) and newt (we’ll tweak).
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

     while (true) {
        input = getchar();

        if (input == '\t') {
            if(strcmp(output.c_str(),previousTabString.c_str()) != 0)
            {
                tabInsertCount = 0;
            } 
            output = tabAutoComplete(output,tabInsertCount); 
            previousTabString = output;
            tabInsertCount++;
            orginalInputWithoutUpAndDown = output;
        }
        else if((int)input == 4)
        {
            if(output.length()==0)
            {
                cout << endl;
                tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                signalQuitHandler();
            }
        }
        else if (input == 27) 
        {
            arrowKeys[0] = getchar();
            arrowKeys[1] = getchar();
            arrowKeys[2] = '\0';

            // Check for Up and Down arrow keys
            if (strcmp(arrowKeys, "[A") == 0) {
                output = upKeyHistory(output);
            }
            else if (strcmp(arrowKeys, "[B") == 0) {
                output = downKeyHistory(output,orginalInputWithoutUpAndDown);
            }
            continue;
        }
        else if (input == '\b' || input == '\x7F') {
            if (output.length()>0) {
                output = output.substr(0,output.length()-1);
                cout << "\r";
                int len = PROMPTLENGTH + output.length() + 1 + 30;
                for(int i=0;i<len;i++)
                {
                    cout << " ";
                }
                cout << "\r";
                display();
                cout << output;
                orginalInputWithoutUpAndDown = output;
            }
        }
        else if (input == '\n') {
            cout << endl;
            break;
        }
        else {
            output = output + input;
            orginalInputWithoutUpAndDown = output;
            cout << input;
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return output;
}