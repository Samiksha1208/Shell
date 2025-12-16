#include <iostream>
#include <vector>
#include <unistd.h>   // open,close,read
#include <fcntl.h>    // used for argument of open system call
#include <sys/stat.h> //mkdir,stat ,chmod
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <dirent.h>    // opendir, readdir, and closedir
#include <sys/types.h> // size_t and time_t
#include <string.h>
#include "header.h"
using namespace std;

// wholeInput: the entire text the user has typed so far on the prompt (e.g. "ec" or "ls fo").
// tabInsertCount: how many times the user pressed TAB in a row (used to decide when to print the full list).
// Returns: a new string that should become the new input shown to the user (with the suggested completion inserted).
string tabAutoComplete(string wholeInput, int tabInsertCount)
{
    // input is a working copy of wholeInput.
    string input = wholeInput;
    // atReturnTimeOutputString will collect the part of the prompt we keep before the word we want to autocomplete (e.g. "ls " if user typed "ls fo").
    string atReturnTimeOutputString = "";

    // if the user is typing the first word, we want to match against these known commands.
    vector<string> commmandList = {"cat", "code", "cd", "ls", "pwd", "mkdir", "rmdir", "pinfo", "cp", "mv", "whoami", "man", "find", "locate", "exit", "echo", "search", "history", "grep", "touch", "sudo", "rm", "clear", "tail", "head", "top", "sort", "more", "less", "sed", "awk", "chmod", "chown", "htop", "ps", "kill", "jobs", "bg", "fg", "uname", "df", "free", "ssh", "scp", "du", "lscpu", "ping", "ip", "ss", "ifconfig", "netstat", "nano", "vim", "vi", "zip", "unzip", "tar", "gzip", "gunzip", "apt"};

    // The loop walks through every character of wholeInput.
    // Whenever it sees a space ' ', it closes the current word (temp) and stores it in spaceSaperatedInput (the list of words). It also appends that word plus a space to atReturnTimeOutputString.
    // After the loop, if something remains in temp (the last word), it also pushes that into the list.
    // If wholeInput = "ls fo", after this:
    // spaceSaperatedInput = ["ls","fo"]
    // atReturnTimeOutputString = "ls " (note the trailing space)
    vector<string> spaceSaperatedInput;
    string temp = "";
    for (int i = 0; i < wholeInput.length(); i++)
    {
        if (wholeInput[i] == ' ')
        {
            spaceSaperatedInput.push_back(temp);
            atReturnTimeOutputString = atReturnTimeOutputString + temp + " ";
            temp = "";
        }
        else
        {
            temp = temp + wholeInput[i];
        }
    }
    if (temp.length() > 0)
    {
        spaceSaperatedInput.push_back(temp);
        temp = "";
    }

    // If wholeInput is empty or ends with a space, then the user is starting a new word — input = "".
    // "ls " → input = "" (user can get suggestions for files)
    // "ls fo" → input = "fo"
    if (wholeInput.length() == 0 || wholeInput[wholeInput.length() - 1] == ' ')
    {
        input = "";
    }
    else
    {
        // Otherwise input is the last word from spaceSaperatedInput
        input = spaceSaperatedInput[spaceSaperatedInput.size() - 1];
    }

    string output = "";
    vector<string> searchList; //// the list we will match against (either command names or file names)
    vector<string> fileList;   // will be filled with files from the current directory

    // If input is empty, function returns immediately the unchanged prefix (no auto insertion). (So empty input returns the prefix as-is.)
    if (input.length() <= 0)
    {
        return atReturnTimeOutputString + output;
    }

    // Get all files of current directory
    string currentPath = presentWorkingDirectory();
    char *dirName = new char[currentPath.size() + 1];
    strcpy(dirName, currentPath.c_str());

    // opens the directory for reading
    DIR *directory = opendir(dirName);

    if (directory)
    {
        struct dirent *tupple;
        // readdir(directory) returns one entry (a struct dirent) at a time. For each returned entry we take tupple->d_name (the file/folder name) and push_back it into fileList.
        // fileList becomes a vector of strings like: [".", "..", "file1.txt", "folderA", ...].
        while ((tupple = readdir(directory)))
        {
            fileList.push_back(tupple->d_name);
        }
    }

    closedir(directory);

    // If there is only one word so far (i.e., we’re completing the first word) OR if the char two positions before the end of the prefix is | or ; (meaning a new command is starting), then we should autocomplete command names.
    // Otherwise we autocomplete file names.
    // "ec" (only one word) → search in commmandList → suggests echo, ec...
    // "ls fo" (two words) → search in fileList → suggests folder1, foo.txt, etc.
    if (spaceSaperatedInput.size() == 1 || (atReturnTimeOutputString.length() > 2 && (atReturnTimeOutputString[atReturnTimeOutputString.length() - 2] == '|' || atReturnTimeOutputString[atReturnTimeOutputString.length() - 2] == ';')))
    {
        searchList = commmandList;
    }
    else
    {
        searchList = fileList;
    }

    // Build suggestions by prefix match and longest common prefix
    string suggestionString = "";
    vector<string> suggestions;

    // Loop through every entry in searchList.
    for (int i = 0; i < searchList.size(); i++)
    {
        // checks if the entry starts with the typed input (that is, prefix match).
        // Example: if input = "fo", "folder" and "foo.txt" match.
        // suggestions vector may look like ["foo.txt","folder"].
        // suggestionString becomes "fo".
        if ((searchList[i].find(input)) == 0)
        {
            // cout<<endl << "startsugges" <<  suggestionString << endl;
            suggestions.push_back(searchList[i]);
            // If first match, set suggestionString equal to it
            if (suggestionString == "")
            {
                suggestionString = searchList[i];
            }
            // For later matches, find the characters common to current suggestionString and the new match, and shorten suggestionString accordingly
            else
            {
                int minLength = min(suggestionString.length(), searchList[i].length());
                string tempSuggestionString = "";
                // cout << " found fule " << searchList[i] << endl;
                for (int j = 0; j < minLength; j++)
                {
                    // cout << suggestionString[j] << " " << searchList[i][j] << endl;
                    if (suggestionString[j] == searchList[i][j])
                    {
                        tempSuggestionString = tempSuggestionString + suggestionString[j];
                    }
                    else
                    {
                        break;
                    }
                }
                suggestionString = tempSuggestionString;
            }
            //  cout<<endl << "endsugges" <<  suggestionString << endl;
        }
    }

    // If nothing matched, do nothing — return what user typed.
    if (suggestions.size() == 0)
    {
        return wholeInput;
    }

    // If exactly one match exists, we want to replace current prompt text with the prefix + the full match.
    else if (suggestions.size() == 1)
    {
        cout << "\r";
        int len = PROMPTLENGTH + input.length() + 30;
        for (int i = 0; i < len; i++)
        {
            cout << " ";
        }
        cout << "\r";
        display();
        // cout << suggestionString;
        cout << (atReturnTimeOutputString + suggestionString);
        // return suggestionString;
        return atReturnTimeOutputString + suggestionString;
    }

    // If more than one suggestion:
    // If tabInsertCount >= 1 (user pressed TAB more than once), print the full list of suggestions (each separated by space) on a line, then redraw prompt and print the common prefix.
    // Otherwise (single TAB press) only redraw prompt and show the common prefix (but don’t list all options).
    // In both cases we return the prefix string to be shown in input.
    else
    {
        if (tabInsertCount >= 1 && suggestions.size() > 1)
        {
            cout << endl;
            for (int i = 0; i < suggestions.size(); i++)
            {
                cout << suggestions[i] << " ";
            }
            cout << endl;
            display();
            // cout << suggestionString;
            cout << (atReturnTimeOutputString + suggestionString);
            // return suggestionString;
            return atReturnTimeOutputString + suggestionString;
        }
        else
        {
            cout << "\r";
            int len = PROMPTLENGTH + input.length() + 30;
            for (int i = 0; i < len; i++)
            {
                cout << " ";
            }
            cout << "\r";
            display();
            // cout << suggestionString;
            cout << (atReturnTimeOutputString + suggestionString);
            // return suggestionString;
            return atReturnTimeOutputString + suggestionString;
        }
    }

    // return suggestionString;
    // As a final fallback, return the prefix + suggestionString
    return atReturnTimeOutputString + suggestionString;
}
