#include<iostream>
#include<stdio.h>
#include<unistd.h>
#include<vector>
#include<string.h>
#include "header.h"
using namespace std;

void cd(vector<string> command)
{
    // This function gives us the path of the folder we are currently in.
    // We save this because:
    // If cd succeeds, this current folder becomes the previous folder (OLDPWD)
    string curentDirectory = presentWorkingDirectory();
    if(command.size() > 2)
    {
        cerr << "Invalid arguments" << endl;
        return;
    }

    // User typed just cd
    else if(command.size() == 1)
    {
        // HOME is a variable that stores your shell’s home folder (like your real home directory).
        // We create a tiny character array called path to hold this string
        char* path = new char[HOME.length()+1];

        // Try to move to HOME folder
        // Move me to the folder written in path
        strcpy(path,HOME.c_str());
        if (chdir(path) == 0) {
            // we set OLDPWD = the folder where we started
            OLDPWD = curentDirectory;
        } 
        else {
            perror("Failed to change directory");
            return;
        }
        delete[] path;
    }
    else
    {
        // cd ~
        // Same as typing just cd.
        if(command[1] == "~")
        {
            char* path = new char[HOME.length()+1];
            strcpy(path,HOME.c_str());
            if (chdir(path) == 0) {
                OLDPWD = curentDirectory;
            } 
            else {
                perror("Failed to change directory");
                return;
            }
            delete[] path;
        }
        // cd -
        // This means “go back to previous folder.”
        else if(command[1] == "-")
        {
            if(OLDPWD == "")
            {
                cerr << "cd: OLDPWD not set" << endl;
            }
            else{
                // Copy OLDPWD into path
                char* path = new char[OLDPWD.length()+1];
                strcpy(path,OLDPWD.c_str());
                // Move to that folder
                if (chdir(path) == 0) {
                    // print new folder
                    cout << presentWorkingDirectory() << endl;
                    // update OLDPWD to the folder we came from
                    OLDPWD = curentDirectory;
                } 
                else {
                    perror("Failed to change directory");
                    return;
                }
                delete[] path;
            }
        }
        // cd testdir
        else
        {
            char* path = new char[command[1].size()+1];
            strcpy(path,command[1].c_str());
            if (chdir(path) == 0) {
                OLDPWD = curentDirectory;
            } 
            else 
            {
                perror("Failed to change directory");
                return;
            }
            delete[] path;
        }
    }

    return;
}