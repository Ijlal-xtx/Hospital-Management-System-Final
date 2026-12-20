#pragma once
// Shared keyboard input and basic CSV validation used by the managers.
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <algorithm>
using namespace std;
int readInt(string prompt)
{
    string line;
    int number;
    char extra;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            throw runtime_error("Input ended");
        stringstream ss(line);
        if ((ss >> number) && !(ss >> extra))
            return number;
        cout << "Please enter a valid whole number.\n";
    }
}
string readText(string prompt)
{
    string text;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, text))
            throw runtime_error("Input ended");
        if (!text.empty() && text.find(',') == string::npos)
            return text;
        cout << "Text cannot be empty or contain commas.\n";
    }
}
void checkFields(const string &line, int expected)
{
    if (count(line.begin(), line.end(), ',') != expected - 1)
        throw runtime_error("Wrong number of CSV fields");
}
int csvInt(const string &text)
{
    size_t used = 0;
    int value = stoi(text, &used);
    if (used != text.size())
        throw runtime_error("Invalid number: " + text);
    return value;
}
bool csvBool(const string &text)
{
    int value = csvInt(text);
    if (value != 0 && value != 1)
        throw runtime_error("Expected 0 or 1");
    return value == 1;
}
bool fileExists(string filename)
{
    ifstream file(filename);
    return file.good();
}
