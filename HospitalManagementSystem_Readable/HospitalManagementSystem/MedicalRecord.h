#pragma once
#include "Common.h"
class MedicalRecord
{
public:
    int recordID;
    int patientID;
    string diagnosis;
    string treatment;
    string notes;
    string date;
    MedicalRecord(int recordID, int patientID, string diagnosis,
                  string treatment, string notes, string date)
    {
        this->recordID = recordID;
        this->patientID = patientID;
        this->diagnosis = diagnosis;
        this->treatment = treatment;
        this->notes = notes;
        this->date = date;
    }
};
class MedicalRecordNode
{
public:
    MedicalRecord record;
    MedicalRecordNode *next;
    MedicalRecordNode(const MedicalRecord &r)
        : record(r)
    {
        next = nullptr;
    }
};
// Linked list of clinical records, searchable by record ID.
class MedicalRecordManager
{
private:
    MedicalRecordNode *head;
    MedicalRecordNode *tail;

public:
    MedicalRecordManager()
    {
        head = tail = nullptr;
    }
    void addRecord(const MedicalRecord &record)
    {
        if (searchRecord(record.recordID) != nullptr)
        {
            cout << "Medical record with ID " << record.recordID
                 << " already exists!" << endl;
            return;
        }
        MedicalRecordNode *newNode = new MedicalRecordNode(record);
        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    }
    MedicalRecord *searchRecord(int recordID)
    {
        MedicalRecordNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->record.recordID == recordID)
            {
                return &temp->record;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    void displayPatientHistory(int patientID)
    {
        MedicalRecordNode *temp = head;
        bool found = false;
        while (temp != nullptr)
        {
            if (temp->record.patientID == patientID)
            {
                found = true;
                cout << "\nRecord ID: " << temp->record.recordID << endl;
                cout << "Patient ID: " << temp->record.patientID << endl;
                cout << "Date: " << temp->record.date << endl;
                cout << "Diagnosis: " << temp->record.diagnosis << endl;
                cout << "Treatment: " << temp->record.treatment << endl;
                cout << "Notes: " << temp->record.notes << endl;
            }
            temp = temp->next;
        }
        if (!found)
        {
            cout << "No medical history found for patient "
                 << patientID << endl;
        }
    }
    void displayAllRecords()
    {
        MedicalRecordNode *temp = head;
        if (temp == nullptr)
        {
            cout << "No medical records available!" << endl;
            return;
        }
        while (temp != nullptr)
        {
            cout << "\nRecord ID: " << temp->record.recordID << endl;
            cout << "Patient ID: " << temp->record.patientID << endl;
            cout << "Date: " << temp->record.date << endl;
            cout << "Diagnosis: " << temp->record.diagnosis << endl;
            cout << "Treatment: " << temp->record.treatment << endl;
            cout << "Notes: " << temp->record.notes << endl;
            temp = temp->next;
        }
    }
    bool saveRecords(string filename)
    {
        ofstream file(filename);
        if (!file)
            return false;
        MedicalRecordNode *temp = head;
        while (temp)
        {
            MedicalRecord &r = temp->record;
            file << r.recordID << ","
                 << r.patientID << ","
                 << r.diagnosis << ","
                 << r.treatment << ","
                 << r.notes << ","
                 << r.date << '\n';
            temp = temp->next;
        }
        file.close();
        return !file.fail();
    }
    bool loadRecords(string filename)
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
                checkFields(line, 6);
                if (line.empty())
                    continue;
                stringstream ss(line);
                string rid, pid, diagnosis, treatment, notes, date;
                getline(ss, rid, ',');
                getline(ss, pid, ',');
                getline(ss, diagnosis, ',');
                getline(ss, treatment, ',');
                getline(ss, notes, ',');
                getline(ss, date);
                MedicalRecord r(csvInt(rid), csvInt(pid),
                                diagnosis, treatment, notes, date);
                addRecord(r);
            }
        }
        catch (const exception &e)
        {
            cerr << filename << " line " << lineNumber << ": " << e.what() << '\n';
            return false;
        }
        return true;
    }
    bool usesPatient(int id)
    {
        for (MedicalRecordNode *p = head; p; p = p->next)
            if (p->record.patientID == id)
                return true;
        return false;
    }
    bool deleteRecord(int id)
    {
        MedicalRecordNode *prev = nullptr;
        MedicalRecordNode *cur = head;
        while (cur && cur->record.recordID != id)
        {
            prev = cur;
            cur = cur->next;
        }
        if (!cur)
            return false;
        if (prev)
            prev->next = cur->next;
        else
            head = cur->next;
        if (tail == cur)
            tail = prev;
        delete cur;
        return true;
    }
};
