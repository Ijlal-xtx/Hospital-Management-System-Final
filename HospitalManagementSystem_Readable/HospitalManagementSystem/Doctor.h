#pragma once
#include "Common.h"
class Doctor
{
public:
    int id;
    string name;
    string specialization;
    bool isAvailable;
    Doctor(int id, string name, string specialization)
    {
        this->id = id;
        this->name = name;
        this->specialization = specialization;
        this->isAvailable = true;
    }
};
class DoctorNode
{
public:
    Doctor doctor;
    DoctorNode *next;
    DoctorNode(const Doctor &d)
        : doctor(d), next(nullptr) {}
};
// Manages doctors and their availability using a linked list.
class DoctorManager
{
private:
    DoctorNode *head, *tail;

public:
    DoctorManager()
    {
        head = tail = nullptr;
    }
    void addDoctor(const Doctor &doctor)
    {
        DoctorNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->doctor.id == doctor.id)
            {
                cout << "Doctor with id " << doctor.id << " already exists! " << endl;
                return;
            }
            temp = temp->next;
        }
        DoctorNode *newNode = new DoctorNode(doctor);
        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    };
    Doctor *searchDoctor(int id)
    {
        DoctorNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->doctor.id == id)
            {
                return &temp->doctor;
            }
            temp = temp->next;
        }
        return nullptr;
    };
    void deleteDoctor(int id)
    {
        if (head == nullptr)
        {
            cout << "Cannot delete - No Doctors added yet! " << endl;
            return;
        }
        if (head->doctor.id == id)
        {
            DoctorNode *nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
            if (head == nullptr)
            {
                head = tail = nullptr;
            }
            return;
        }
        DoctorNode *temp = head;
        while (temp != nullptr && temp->next != nullptr && temp->next->doctor.id != id)
        {
            temp = temp->next;
        }
        if (temp != nullptr && temp->next != nullptr && temp->next->doctor.id == id)
        {
            if (temp->next == tail)
            {
                delete temp->next;
                tail = temp;
                tail->next = nullptr;
            }
            else
            {
                DoctorNode *nodeToDelete = temp->next;
                temp->next = nodeToDelete->next;
                delete nodeToDelete;
            }
        }
        else
        {
            cout << "Cannot delete! - No Doctor with id: " << id << " was found " << endl;
        }
    };
    void displayAllDoctors()
    {
        DoctorNode *temp = head;
        while (temp != nullptr)
        {
            cout << "Doctor ID: " << temp->doctor.id << endl;
            cout << "Doctor Name: " << temp->doctor.name << endl;
            cout << "Doctor Specialization: " << temp->doctor.specialization << endl;
            cout << endl;
            temp = temp->next;
        }
    };
    bool saveDoctors(string filename)
    {
        ofstream file(filename);
        if (!file.is_open())
        {
            cout << "Error opening doctor file!" << endl;
            return false;
        }
        DoctorNode *temp = head;
        while (temp != nullptr)
        {
            file << temp->doctor.id << ","
                 << temp->doctor.name << ","
                 << temp->doctor.specialization << ","
                 << temp->doctor.isAvailable
                 << endl;
            temp = temp->next;
        }
        file.close();
        return !file.fail();
    }
    bool loadDoctors(string filename)
    {
        ifstream file(filename);
        if (!file.is_open())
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
                string id, name, isAvailable, specialization;
                getline(ss, id, ',');
                getline(ss, name, ',');
                getline(ss, specialization, ',');
                getline(ss, isAvailable);
                Doctor d(csvInt(id), name, specialization);
                if (d.id <= 0)
                    throw runtime_error("Invalid doctor ID");
                d.isAvailable = csvBool(isAvailable);
                this->addDoctor(d);
            }
        }
        catch (const exception &e)
        {
            cerr << filename << " line " << lineNumber << ": " << e.what() << '\n';
            return false;
        }
        return true;
    };
};
