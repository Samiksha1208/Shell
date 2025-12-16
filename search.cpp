#include<iostream>
#include<vector>
#include <dirent.h>         // opendir, readdir, and closedir
#include <sys/types.h>      // size_t and time_t
#include<string.h>
#include <sys/stat.h>       // struct stat
#include <pwd.h>            // struct passwd, getpwuid
#include <grp.h>            // struct group , getgrgid
#include <ctime>            // strftime
#include <iomanip>
#include "header.h"
using namespace std;

// recursive search
// given a directory name (like "." or "/home") and a name to search (like "notes.txt"), returns true if found, otherwise false.
bool fileFoundInDirectory(string diriectoryName,string searchFileName)
{
    // Make a new C-style text box in memory (on the heap) big enough to hold the directory name and a terminating zero character. (This is because opendir expects a C-style string, not a C++ string.)
    char* dirName = new char[diriectoryName.length()+1];
    // Copy the text from the C++ string into that C-style buffer we just made.
    strcpy(dirName,diriectoryName.c_str());

    // Ask the operating system to open the directory named by dirName
    DIR *directory = opendir(dirName);

    // Build a C++ string that will be used to make full paths for subfolders. It appends a slash (/) at the end so later currentPath + subfolderName becomes "/home/user/sub".
    string currentPath = diriectoryName + "/";

    // Check if opendir succeeded. If directory is not NULL, enter the block
    if(directory)
    {
        // Make a variable tupple (a pointer) that will hold information about one entry in the directory
        struct dirent *tupple;

        // read the next entry in the directory. readdir returns NULL when there are no more entries. Each time it returns a dirent structure that includes the entry name (like "file.txt") and the entry type (file or directory).
        while ((tupple = readdir(directory))) {
            // cout << tupple->d_name << endl;

            // If the entry name is "." (current folder) or ".." (parent folder), skip it. Those are special entries that would cause infinite loops if we recursed.
            if(strcmp((tupple->d_name) ,".") == 0 || strcmp((tupple->d_name) ,"..") == 0)
            {
                continue;
            }

            // If the name of this entry equals the search name (for example, tupple->d_name is "notes.txt" and we search for "notes.txt"), then we found it.
            if(strcmp((tupple->d_name),searchFileName.c_str()) ==0)
            {
                closedir(directory);
                return true;
            }
            // If this entry is a directory (not a normal file), then we should search inside it. d_type tells us the entry type; DT_DIR means directory.
            if((tupple->d_type) == DT_DIR)
            {
                if(fileFoundInDirectory(currentPath+(tupple->d_name),searchFileName))
                {
                    closedir(directory);
                    return true;
                }
            }
        }
    }
    closedir(directory);
    return false;
}

// This is the user-facing function that the shell calls when user types search <name>.
void search(vector<string> command)
{
    // A flag to remember whether we found the file.
    bool output = false;
    if(command.size()>1)
    {
        string searchFileName = command[1];
        // Start searching at the current folder .
        string currentDir = ".";
        if(fileFoundInDirectory(currentDir,searchFileName))
        {
            output = true;
        }
    }
    if(output)
    {
        cout << "True" << endl;
    }
    else
    {
        cout << "False" << endl;
    }
    return;
}