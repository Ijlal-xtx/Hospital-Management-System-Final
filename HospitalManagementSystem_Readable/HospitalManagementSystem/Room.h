#pragma once
#include "Common.h"
class Room
{
public:
    int roomNumber;
    string roomType;
    bool isOccupied;
    int patientID;
    Room(int roomNumber, string roomType)
    {
        this->roomNumber = roomNumber;
        this->roomType = roomType;
        this->isOccupied = false;
        this->patientID = -1;
    }
};
class RoomNode
{
public:
    Room room;
    RoomNode *next;
    RoomNode(const Room &r)
        : room(r), next(nullptr) {}
};
// Room list stores occupancy and the assigned patient ID.
class RoomManager
{
private:
    RoomNode *head;
    RoomNode *tail;

public:
    RoomManager()
    {
        head = tail = nullptr;
    };
    void addRoom(const Room &room)
    {
        RoomNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->room.roomNumber == room.roomNumber)
            {
                cout << "Room number " << room.roomNumber << " already exists! " << endl;
                return;
            }
            temp = temp->next;
        }
        RoomNode *newNode = new RoomNode(room);
        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    };
    Room *searchRoom(int roomNumber)
    {
        RoomNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->room.roomNumber == roomNumber)
            {
                return &temp->room;
            }
            temp = temp->next;
        }
        return nullptr;
    };
    void deleteRoom(int roomNumber)
    {
        if (head == nullptr)
        {
            cout << "Cannot delete - No rooms added yet! " << endl;
            return;
        }
        if (head->room.roomNumber == roomNumber)
        {
            if (head->room.isOccupied)
            {
                cout << "Cannot Delete - Room is occupied" << endl;
                return;
            }
            RoomNode *nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
            if (head == nullptr)
            {
                head = tail = nullptr;
            }
            return;
        }
        RoomNode *temp = head;
        while (temp != nullptr && temp->next != nullptr && temp->next->room.roomNumber != roomNumber)
        {
            temp = temp->next;
        }
        if (temp != nullptr && temp->next != nullptr && temp->next->room.roomNumber == roomNumber)
        {
            if (temp->next->room.isOccupied)
            {
                cout << "Cannot Delete - Room is occupied" << endl;
                return;
            }
            if (temp->next == tail)
            {
                delete temp->next;
                tail = temp;
                tail->next = nullptr;
            }
            else
            {
                RoomNode *nodeToDelete = temp->next;
                temp->next = nodeToDelete->next;
                delete nodeToDelete;
            }
        }
        else
        {
            cout << "Cannot delete! - No room with number: " << roomNumber << " was found " << endl;
        }
    };
    void displayAllRooms()
    {
        RoomNode *temp = head;
        while (temp != nullptr)
        {
            cout << "Room Number: " << temp->room.roomNumber << endl;
            cout << "Room Type: " << temp->room.roomType << endl;
            cout << "Occupied? " << temp->room.isOccupied << endl;
            cout << "Patient id: " << temp->room.patientID << endl;
            cout << endl;
            temp = temp->next;
        }
    };
    bool saveRooms(string filename)
    {
        ofstream file(filename);
        if (!file)
            return false;
        RoomNode *temp = head;
        while (temp)
        {
            Room &r = temp->room;
            file << r.roomNumber << ","
                 << r.roomType << ","
                 << r.isOccupied << ","
                 << r.patientID << '\n';
            temp = temp->next;
        }
        file.close();
        return !file.fail();
    }
    bool loadRooms(string filename)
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
                if (line.empty())
                    continue;
                stringstream ss(line);
                string number, type, occupied, patientID;
                getline(ss, number, ',');
                getline(ss, type, ',');
                getline(ss, occupied, ',');
                getline(ss, patientID);
                Room r(csvInt(number), type);
                if (r.roomNumber <= 0)
                    throw runtime_error("Invalid room number");
                r.isOccupied = csvBool(occupied);
                r.patientID = csvInt(patientID);
                addRoom(r);
            }
        }
        catch (const exception &e)
        {
            cerr << filename << " line " << lineNumber << ": " << e.what() << '\n';
            return false;
        }
        return true;
    }
};
