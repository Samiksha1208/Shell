#include <iostream>
#include <vector>
#include <unistd.h>   // open,close,read
#include <fcntl.h>    // used for argument of open system call
#include <sys/stat.h> //mkdir,stat ,chmod
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "header.h"
using namespace std;

// issue is in storing it in file

void createHistoryFile()
{
    // Open the file named by HISTORYFILENAME
    // O_WRONLY | O_CREAT means: open to write; if the file does not exist, create
    int writeFileDescriptor = open(HISTORYFILENAME.c_str(), O_WRONLY | O_CREAT, 0644);
    if (writeFileDescriptor >= 0)
    {
        // close the file immediately. This ensures the file exists but we didn’t write anything to it.
        close(writeFileDescriptor);
    }
}

// If user wrote history N, command[1] is that N
void showHistory(vector<string> command)
{
    // limit = 10 means: by default show last 10 commands
    int limit = 10;
    if (command.size() > 1)
    {
        limit = stoi(command[1]);
        // If user asks for more than 20, print a message and stop
        if (limit > 20)
        {
            cout << "Only 20 commands available in history" << endl;
            return;
        }
    }
    // Open the history file for reading (inputFile).
    ifstream inputFile(HISTORYFILENAME.c_str());
    // Create an empty list output to store lines we will read
    vector<string> output;

    // If file opened:
    // Read lines one by one with getline.
    // Stop when we read limit lines or file ends.
    // Store each read line into output (in the same order we read).
    // Close the file.
    if (inputFile.is_open())
    {
        string line;
        int lineCount = 0;

        while (lineCount < limit && getline(inputFile, line))
        {
            output.push_back(line);
            lineCount++;
        }
        inputFile.close();
    }

    // Print the lines in output in reverse order (from last read to first).
    // This makes the printed order go from older → newer among the block chosen
    for (int i = output.size() - 1; i >= 0; i--)
    {
        cout << output[i] << endl;
    }
}

void writeHistory(string input)
{
    // Open the history file for reading (fileW).
    ifstream fileW(HISTORYFILENAME.c_str(), std::ios::in | std::ios::out);
    // Create a list linesOfFiles to hold the current lines from file
    vector<string> linesOfFiles;
    if (fileW.is_open())
    {
        int totalNoOfLines = 0;
        string line;

        // If file opened:
        // Read all lines from top to bottom, push each into linesOfFiles.
        // After reading, check if linesOfFiles[0] (the first line in file — newest command in your design) is equal to input.
        // If so, the command is identical to the most recent one already saved, so close file and stop — we avoid duplicate consecutive entries
        while (getline(fileW, line))
        {
            linesOfFiles.push_back(line);
        }

        if (linesOfFiles.size() > 0 && linesOfFiles[0] == input)
        {
            // cout << "Already exist" << endl;
            fileW.close();
            return;
        }
    }

    // Open file for writing and truncate it (erase everything). We will rewrite the file with the new top entry and up to 19 older ones.
    ofstream writefile(HISTORYFILENAME.c_str(), ofstream::out | ofstream::trunc);

    // If we successfully opened for writing:
    // Clear the in-memory history vector HISTORYDATAINVECTOR.
    // Put the new command input at the front of that vector.
    // Append newline to input and write it as the first line of the file.
    if (writefile.is_open())
    {
        HISTORYDATAINVECTOR.clear();
        HISTORYDATAINVECTOR.push_back(input);

        input = input + "\n";

        writefile << input;

        // Decide how many old lines to write back after the new one:
        // writeBack is the number of old lines available.
        // If there are 20 or more old lines, we set writeBack = 19 so total (1 new + 19 old) = 20 entries.
        int writeBack = linesOfFiles.size();
        // cout << "file size " << writeBack << endl;
        if (writeBack >= 20)
        {
            writeBack = 19;
        }

        // cout << "new write back " << writeBack << endl;
        // For the chosen number of old lines, write each one back into the file (in original order) and push them into the in-memory vector after the new entry.
        // Close the file.
        for (int i = 0; i < writeBack; i++)
        {
            writefile << (linesOfFiles[i] + "\n");
            HISTORYDATAINVECTOR.push_back(linesOfFiles[i]);
        }
        writefile.close();
    }
}

// Open the history file for reading.
// For every line found, push it onto the in-memory list HISTORYDATAINVECTOR.
// Close file.
// Result: after this runs, HISTORYDATAINVECTOR[0] is the top line of the file (most recent), next entries are older.
void getHistoryFileDataIntoVector()
{
    ifstream inputFile(HISTORYFILENAME.c_str());
    if (inputFile.is_open())
    {
        string line;
        int lineCount = 0;

        while (getline(inputFile, line))
        {
            HISTORYDATAINVECTOR.push_back(line);
        }
        inputFile.close();
    }
}

// Start function that returns a string (the command from history to show).
string upKeyHistory(string input)
{
    string output = "";
    // historyVectorSize is the last index available in HISTORYDATAINVECTOR (size-1).
    int historyVectorSize = (HISTORYDATAINVECTOR.size() - 1);

    // Move the pointer HISTORYVECTORCOUNT as the user pressed Up
    // If the pointer is already at or past the end or at the cap 19, reset it to the last valid index (don't go beyond).
    if (HISTORYVECTORCOUNT >= historyVectorSize || HISTORYVECTORCOUNT >= 19)
    {
        HISTORYVECTORCOUNT = HISTORYDATAINVECTOR.size() - 1;
    }
    // Otherwise, increase the pointer by 1 to show an older command
    else
    {
        HISTORYVECTORCOUNT++;
    }
    // If there is at least one history entry...
    if (HISTORYDATAINVECTOR.size() > 0)
    {
        // Print carriage return \r to move cursor to start of current line.
        cout << "\r";

        // Compute len (a number of spaces to print) using prompt size and input length — this is used to erase the current line.
        int len = PROMPTLENGTH + input.length() + 1 + 10;
        // Print len spaces to erase the visible line.
        for (int i = 0; i < len; i++)
        {
            cout << " ";
        }
        // Print \r again to return cursor to beginning.
        cout << "\r";

        // Call display() to print the prompt again.
        display();
        // Print the history entry at HISTORYVECTORCOUNT
        cout << HISTORYDATAINVECTOR[HISTORYVECTORCOUNT];

        // Save that entry into output.
        output = HISTORYDATAINVECTOR[HISTORYVECTORCOUNT];
    }
    else
    {
        // If there is no history (size()==0) set HISTORYVECTORCOUNT = -1 meaning "not in history mode".
        HISTORYVECTORCOUNT = -1;
    }
    return output;
}

string downKeyHistory(string input, string orginalInputWithoutUpAndDown)
{
    string output = "";
    if (HISTORYVECTORCOUNT <= 0)
    {
        HISTORYVECTORCOUNT = -1;
    }
    else
    {
        HISTORYVECTORCOUNT--;
    }
    if (HISTORYDATAINVECTOR.size() > 0 && HISTORYVECTORCOUNT >= 0)
    {
        cout << "\r";
        int len = PROMPTLENGTH + input.length() + 1 + 10;
        for (int i = 0; i < len; i++)
        {
            cout << " ";
        }
        cout << "\r";
        display();
        cout << HISTORYDATAINVECTOR[HISTORYVECTORCOUNT];
        output = HISTORYDATAINVECTOR[HISTORYVECTORCOUNT];
    }
    else
    {
        cout << "\r";
        int len = PROMPTLENGTH + input.length() + 10;
        for (int i = 0; i < len; i++)
        {
            cout << " ";
        }
        cout << "\r";
        display();
        cout << orginalInputWithoutUpAndDown;
        output = orginalInputWithoutUpAndDown;
    }
    return output;
}
