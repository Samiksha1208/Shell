#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "header.h"
using namespace std;

// command = ["sleep", "5", "&"]
bool bgfg(vector<string> command)
{
    bool returnValue = true;

    // backgroundProcess will tell us whether the command ends with &
    bool backgroundProcess = false;

    // If last element in command is "&" → this means user wants to run the program in background
    // Remove & from the list because we don’t pass it to the program
    // Before: ["sleep","5","&"]
    // After:  ["sleep","5"]
    // backgroundProcess = true
    if (command.size() != 0 && command[command.size() - 1] == "&")
    {
        backgroundProcess = true;
        command.pop_back();
    }

    // fork() makes two copies of this running program
    // one is parent
    // the other is child
    // parent gets: pid = child's PID (positive number like 1234)
    // child gets: pid = 0
    pid_t pid = fork();
    // cout << pid << endl;

    if (pid == -1)
    {
        perror("fork");
        returnValue = false;
    }

    // CHILD PROCESS
    else if (pid == 0)
    {
        if (backgroundProcess)
        {
            // Detach from the terminal
            // It disconnects the child from the terminal
            // Good for background jobs so Ctrl+C doesn't kill them
            setsid();
        }

        // This builds a single string like
        // "sleep 5"
        string commandString;
        for (auto ele : command)
        {
            commandString = commandString + ele + " ";
        }
        if (commandString.length() > 0)
        {
            commandString = commandString.substr(0, commandString.length() - 1);
        }

        // This converts:
        // ["sleep","5"]
        // into:
        // charInputArgs[0] → "sleep"
        // charInputArgs[1] → "5"
        // charInputArgs[2] → NULL
        // This is necessary because execvp() does NOT accept C++ strings, it wants C-style strings.
        char *charInputArgs[command.size() + 1];
        for (int i = 0; i < command.size(); i++)
        {
            charInputArgs[i] = const_cast<char *>(command[i].c_str());
        }
        charInputArgs[command.size()] = NULL;

        // execvp("sleep", ["sleep","5",NULL]);
        // If execvp succeeds → child becomes the sleep program
        if (execvp(charInputArgs[0], charInputArgs) == -1)
        {
            perror("Command Not Found");
            exit(1);
        }
    }
    // PARENT PROCESS
    else
    {
        // If FOREGROUND:
        // Set global variable CURRENTFOREGROUND = pid
        // Wait for child to finish using waitpid()
        if (!backgroundProcess)
        {
            int status;
            // cout << "at time of creatiopn "  << pid << endl;
            CURRENTFOREGROUND = pid;
            waitpid(pid, &status, 0);
        }
        // If BACKGROUND
        // Print the PID to user
        // Do NOT wait
        else
        {
            cout << pid << endl;
            // setpgid(pid, pid);

            // // Install a signal handler for Ctrl+C (SIGINT)
            // signal(SIGINT, [](int signal) {
            //     // Terminate the child process
            //     kill(-pid, SIGINT);
            //     exit(0);
            // });
        }
    }

    return returnValue;
}
