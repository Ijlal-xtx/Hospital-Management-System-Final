#pragma once
#include "Common.h"
class Patient
{
public:
    int id;
    string name;
    int age;
    string gender;
    string phone;
    string address;
    bool isAdmitted;
    Patient()
    {
        this->isAdmitted = false;
    }
    Patient(int id, string name, int age, string gender, string phone, string address)
    {
        this->id = id;
        this->name = name;
        this->age = age;
        this->gender = gender;
        this->phone = phone;
        this->address = address;
        this->isAdmitted = false;
    }
};
class PatientNode
{
public:
    Patient patient;
    PatientNode *next;
    PatientNode(const Patient &p)
        : patient(p), next(nullptr)
    {
    }
};
// Singly linked list that owns patient records.
class PatientManager
{
private:
    PatientNode *head, *tail;

public:
    PatientManager()
    {
        head = nullptr;
        tail = nullptr;
    }
    void addPatient(const Patient &patient)
    {
        PatientNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->patient.id == patient.id)
            {
                cout << "Patient with id " << patient.id << " already exists! " << endl;
                return;
            }
            temp = temp->next;
        }
        PatientNode *newNode = new PatientNode(patient);
        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    };
    Patient *searchPatient(int id)
    {
        PatientNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->patient.id == id)
            {
                return &temp->patient;
            }
            temp = temp->next;
        }
        return nullptr;
    };
    void deletePatient(int id)
    {
        if (head == nullptr)
        {
            cout << "Cannot delete - No patients added yet! " << endl;
            return;
        }
        if (head->patient.id == id)
        {
            PatientNode *nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
            if (head == nullptr)
            {
                head = tail = nullptr;
            }
            return;
        }
        PatientNode *temp = head;
        while (temp != nullptr && temp->next != nullptr && temp->next->patient.id != id)
        {
            temp = temp->next;
        }
        if (temp != nullptr && temp->next != nullptr && temp->next->patient.id == id)
        {
            if (temp->next == tail)
            {
                delete temp->next;
                tail = temp;
                tail->next = nullptr;
            }
            else
            {
                PatientNode *nodeToDelete = temp->next;
                temp->next = nodeToDelete->next;
                delete nodeToDelete;
            }
        }
        else
        {
            cout << "Cannot delete! - No patient with id: " << id << " was found " << endl;
        }
    };
    void displayAllPatients()
    {
        PatientNode *temp = head;
        while (temp != nullptr)
        {
            cout << "Patient ID: " << temp->patient.id << endl;
            cout << "Patient Name: " << temp->patient.name << endl;
            cout << "Patient Age: " << temp->patient.age << endl;
            cout << "Patient Gender: " << temp->patient.gender << endl;
            cout << "Patient Phone: " << temp->patient.phone << endl;
            cout << "Patient Address: " << temp->patient.address << endl;
            cout << endl;
            temp = temp->next;
        }
    };
    int getPatientCount()
    {
        int count = 0;
        PatientNode *temp = head;
        while (temp != nullptr)
        {
            count++;
            temp = temp->next;
        }
        return count;
    }
    // BST, hash, sorting and binary search use pointers to these same patients.
    Patient **getPatientArray()
    {
        int size = getPatientCount();
        Patient **arr = new Patient *[size];
        PatientNode *temp = head;
        for (int i = 0; i < size; i++)
        {
            arr[i] = &temp->patient;
            temp = temp->next;
        }
        return arr;
    }
    bool savePatients(string filename)
    {
        ofstream file(filename);
        if (!file.is_open())
        {
            cout << "Error opening patient file!" << endl;
            return false;
        }
        PatientNode *temp = head;
        while (temp != nullptr)
        {
            file << temp->patient.id << ","
                 << temp->patient.name << ","
                 << temp->patient.age << ","
                 << temp->patient.gender << ","
                 << temp->patient.phone << ","
                 << temp->patient.address << ","
                 << temp->patient.isAdmitted << '\n';
            temp = temp->next;
        }
        file.close();
        return !file.fail();
    }
    bool loadPatients(string filename)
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
                checkFields(line, 7);
                stringstream ss(line);
                string id, name, age, gender;
                string phone, address, isAdmitted;
                getline(ss, id, ',');
                getline(ss, name, ',');
                getline(ss, age, ',');
                getline(ss, gender, ',');
                getline(ss, phone, ',');
                getline(ss, address, ',');
                getline(ss, isAdmitted);
                Patient p(csvInt(id), name, csvInt(age), gender, phone, address);
                if (p.id <= 0 || p.age < 0 || p.age > 120)
                    throw runtime_error("Invalid patient ID or age");
                p.isAdmitted = csvBool(isAdmitted);
                this->addPatient(p);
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
