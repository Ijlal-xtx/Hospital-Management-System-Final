#pragma once
#include "Patient.h"
class HashNode
{
public:
    Patient *patient;
    HashNode *next;
    HashNode(Patient *p)
    {
        next = nullptr;
        patient = p;
    }
};
// Hash table uses separate chaining for patient ID collisions.
class PatientHashTable
{
private:
    static const int TABLE_SIZE = 10;
    HashNode *table[TABLE_SIZE];
    int hashFunction(int id)
    {
        return id % TABLE_SIZE;
    }

public:
    PatientHashTable()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            table[i] = nullptr;
        }
    }
    void insert(Patient *patient)
    {
        if (search(patient->id) != nullptr)
        {
            cout << "Patient already exists!" << endl;
            return;
        }
        int index = hashFunction(patient->id);
        HashNode *newNode = new HashNode(patient);
        if (table[index] == nullptr)
        {
            table[index] = newNode;
        }
        else
        {
            newNode->next = table[index];
            table[index] = newNode;
        }
    };
    Patient *search(int patientID)
    {
        int index = hashFunction(patientID);
        HashNode *temp = table[index];
        while (temp != nullptr)
        {
            if (temp->patient->id == patientID)
            {
                return temp->patient;
            }
            temp = temp->next;
        }
        return nullptr;
    };
    void display()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            cout << "Bucket " << i << ": ";
            HashNode *bucket = table[i];
            if (bucket == nullptr)
            {
                cout << "null" << endl;
            }
            else
            {
                while (bucket != nullptr)
                {
                    cout << bucket->patient->id << " -> ";
                    bucket = bucket->next;
                }
                cout << endl;
            }
        }
    };
    bool removePatient(int patientID)
    {
        int index = hashFunction(patientID);
        HashNode *temp = table[index];
        if (temp == nullptr)
        {
            return false;
        }
        if (temp->patient->id == patientID)
        {
            table[index] = temp->next;
            delete temp;
            return true;
        }
        while (temp != nullptr && temp->next != nullptr && temp->next->patient->id != patientID)
        {
            temp = temp->next;
        }
        if (temp != nullptr && temp->next != nullptr && temp->next->patient->id == patientID)
        {
            HashNode *nodeToDelete = temp->next;
            temp->next = nodeToDelete->next;
            delete nodeToDelete;
            return true;
        }
        else
        {
            return false;
        }
    };
};
