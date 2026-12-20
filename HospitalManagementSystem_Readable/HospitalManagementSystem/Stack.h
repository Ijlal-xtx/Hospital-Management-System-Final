#pragma once
#include "Common.h"
class LogEntry
{
public:
    int logID;
    string date;
    string action;
    string description;
    LogEntry(int id, string date, string action, string description)
    {
        this->logID = id;
        this->date = date;
        this->action = action;
        this->description = description;
    }
};
class LogNode
{
public:
    LogEntry log;
    LogNode *next;
    LogNode(const LogEntry &entry)
        : log(entry)
    {
        next = nullptr;
    }
};
// LIFO stack: the newest hospital activity is on top.
class LogStack
{
private:
    LogNode *top;

public:
    LogStack()
    {
        top = nullptr;
    }
    void push(const LogEntry &entry)
    {
        LogNode *newNode = new LogNode(entry);
        if (top == nullptr)
        {
            top = newNode;
            return;
        }
        newNode->next = top;
        top = newNode;
    };
    void pop()
    {
        if (top == nullptr)
        {
            cout << "Log stack is empty " << endl;
            return;
        }
        LogNode *temp = top;
        top = top->next;
        delete temp;
    };
    LogEntry *peek()
    {
        if (top == nullptr)
        {
            cout << "Log stack is empty " << endl;
            return nullptr;
        }
        return &top->log;
    };
    LogEntry *searchByID(int logID)
    {
        if (top == nullptr)
        {
            cout << "Log stack is empty " << endl;
            return nullptr;
        }
        LogNode *temp = top;
        while (temp != nullptr)
        {
            if (temp->log.logID == logID)
            {
                return &temp->log;
            }
            temp = temp->next;
        }
        return nullptr;
    };
    void searchByDate(string date)
    {
        if (top == nullptr)
        {
            cout << "Log stack is empty " << endl;
            return;
        }
        bool found = false;
        LogNode *temp = top;
        while (temp != nullptr)
        {
            if (temp->log.date == date)
            {
                cout << "Log ID: " << temp->log.logID << endl;
                cout << "Date: " << temp->log.date << endl;
                cout << "Action: " << temp->log.action << endl;
                cout << "Description: " << temp->log.description << endl;
                cout << "-----------------------------" << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found)
        {
            cout << "No logs found for this date." << endl;
        }
    };
    void displayLogs()
    {
        if (top == nullptr)
        {
            cout << "No logs available!" << endl;
            return;
        }
        LogNode *temp = top;
        while (temp != nullptr)
        {
            cout << "Log ID: " << temp->log.logID << endl;
            cout << "Date: " << temp->log.date << endl;
            cout << "Action: " << temp->log.action << endl;
            cout << "Description: " << temp->log.description << endl;
            cout << "-----------------------------" << endl;
            temp = temp->next;
        }
    }
    // Save oldest first so pushing loaded entries recreates stack order.
    void saveBottomToTop(LogNode *node, ofstream &file)
    {
        if (!node)
            return;
        saveBottomToTop(node->next, file);
        LogEntry &l = node->log;
        file << l.logID << ","
             << l.date << ","
             << l.action << ","
             << l.description << '\n';
    }
    bool saveLogs(string filename)
    {
        ofstream file(filename);
        if (!file)
            return false;
        saveBottomToTop(top, file);
        file.close();
        return !file.fail();
    }
    bool loadLogs(string filename)
    {
        ifstream file(filename);
        if (!file)
            return false;
        string line;
        int lineNumber = 0;
        try
        {
            while (getline(file, line))
            {
                ++lineNumber;
                if (line.empty())
                    continue;
                checkFields(line, 4);
                stringstream ss(line);
                string id, date, action, description;
                getline(ss, id, ',');
                getline(ss, date, ',');
                getline(ss, action, ',');
                getline(ss, description);
                push(LogEntry(csvInt(id), date, action, description));
            }
        }
        catch (const exception &e)
        {
            cerr << filename << " line " << lineNumber << ": " << e.what() << '\n';
            return false;
        }
        return true;
    }
    int getMaxLogID()
    {
        int highest = 0;
        for (LogNode *p = top; p != nullptr; p = p->next)
            if (p->log.logID > highest)
                highest = p->log.logID;
        return highest;
    }
};
