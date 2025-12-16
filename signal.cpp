#include <iostream>
#include <cstdlib>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include "header.h"

using namespace std;

// Defines a function named signalInputHandler that takes one number signum (the signal number).
// This function is meant to be called automatically by the OS when a signal (like Ctrl-C) arrives — you register it elsewhere using signal(SIGINT, signalInputHandler) or sigaction.
void signalInputHandler(int signum)
{
    // Check if the shell currently has a foreground child process running
    // CURRENTFOREGROUND holds the PID of the running foreground program; MAINPROCESSPID is the shell’s own PID.
    // If they are different, it means some external program (like sleep or vim) is running in foreground.
    if (CURRENTFOREGROUND != MAINPROCESSPID)
    {
        // System call: kill(pid, signal) — sends a signal to the process with id pid.
        // Here we send SIGINT to the foreground child process. That tells the child “you were interrupted” (same as pressing Ctrl-C for that program).
        // Effect: the child program usually will stop or exit, unless it handles SIGINT itself.
        kill(CURRENTFOREGROUND, SIGINT);

        // After sending the signal, the shell sets CURRENTFOREGROUND back to the shell’s own PID
        CURRENTFOREGROUND = MAINPROCESSPID;
    }
    else
    {
        // Print a newline to the screen
        cout << endl;
    }
}

// A second handler function. This one has no parameter. It’s probably intended to be used for SIGQUIT or similar. 
// If this handler is invoked, the program (shell) will exit immediately
void signalQuitHandler()
{
    // exit(status) — stops the whole program immediately, returning status to the OS.
    // exit(0) means “quit cleanly, with success status 0.”
    exit(0);
}

void signalBGHandler(int signum)
{
    // is there a foreground child running?
    if (CURRENTFOREGROUND != MAINPROCESSPID)
    {
        // Send SIGINT to the foreground child — same as before
        kill(CURRENTFOREGROUND, SIGINT);
        // Reset foreground tracking back to shell
        CURRENTFOREGROUND = MAINPROCESSPID;
    }
    else
    {
        cout << endl;
    }
}
