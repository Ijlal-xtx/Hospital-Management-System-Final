#pragma once
#include "Common.h"
class Admission
{
public:
    int admissionID;
    int patientID;
    int doctorID;
    int roomNumber;
    string admissionDate;
    string dischargeDate;
    bool isActive;
    Admission(int admissionID, int patientID, int doctorID,
              int roomNumber, string admissionDate)
    {
        this->admissionID = admissionID;
        this->patientID = patientID;
        this->doctorID = doctorID;
        this->roomNumber = roomNumber;
        this->admissionDate = admissionDate;
        this->dischargeDate = "";
        this->isActive = true;
    }
};
class AdmissionNode
{
public:
    Admission admission;
    AdmissionNode *next;
    AdmissionNode(const Admission &a)
        : admission(a), next(nullptr) {}
};
// Linked list of current and past admissions.
class AdmissionManager
{
private:
    AdmissionNode *head;
    AdmissionNode *tail;

public:
    AdmissionManager()
    {
        head = tail = nullptr;
    }
    void addAdmission(const Admission &admission)
    {
        AdmissionNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->admission.admissionID == admission.admissionID)
            {
                cout << "Admission id " << admission.admissionID << " already exists! " << endl;
                return;
            }
            temp = temp->next;
        }
        AdmissionNode *newNode = new AdmissionNode(admission);
        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    };
    Admission *searchAdmission(int admissionID)
    {
        AdmissionNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->admission.admissionID == admissionID)
            {
                return &temp->admission;
            }
            temp = temp->next;
        }
        return nullptr;
    };
    void displayAllAdmissions()
    {
        AdmissionNode *temp = head;
        while (temp != nullptr)
        {
            cout << "Admission id: " << temp->admission.admissionID << endl;
            cout << "Active?: " << temp->admission.isActive << endl;
            cout << "Admission Date: " << temp->admission.admissionDate << endl;
            cout << "Room Number: " << temp->admission.roomNumber << endl;
            cout << "Patient id: " << temp->admission.patientID << endl;
            cout << "Doctor id: " << temp->admission.doctorID << endl;
            cout << "Discharge Date: " << temp->admission.dischargeDate << endl;
            cout << endl;
            temp = temp->next;
        }
    };
    bool saveAdmissions(string filename)
    {
        ofstream file(filename);
        if (!file)
            return false;
        AdmissionNode *temp = head;
        while (temp)
        {
            Admission &a = temp->admission;
            file << a.admissionID << ","
                 << a.patientID << ","
                 << a.doctorID << ","
                 << a.roomNumber << ","
                 << a.admissionDate << ","
                 << a.dischargeDate << ","
                 << a.isActive << '\n';
            temp = temp->next;
        }
        file.close();
        return !file.fail();
    }
    bool loadAdmissions(string filename)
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
                checkFields(line, 7);
                stringstream ss(line);
                string aid, pid, did, room, date, discharge, active;
                getline(ss, aid, ',');
                getline(ss, pid, ',');
                getline(ss, did, ',');
                getline(ss, room, ',');
                getline(ss, date, ',');
                getline(ss, discharge, ',');
                getline(ss, active);
                Admission a(csvInt(aid), csvInt(pid), csvInt(did),
                            csvInt(room), date);
                a.dischargeDate = discharge;
                a.isActive = csvBool(active);
                addAdmission(a);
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
        AdmissionNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->admission.patientID == id)
                return true;
            temp = temp->next;
        }
        return false;
    }
    bool usesDoctor(int id)
    {
        AdmissionNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->admission.doctorID == id)
                return true;
            temp = temp->next;
        }
        return false;
    }
    bool usesRoom(int id)
    {
        AdmissionNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->admission.roomNumber == id)
                return true;
            temp = temp->next;
        }
        return false;
    }
    int countActive()
    {
        int count = 0;
        AdmissionNode *temp = head;
        while (temp != nullptr)
        {
            if (temp->admission.isActive)
                count++;
            temp = temp->next;
        }
        return count;
    }
};
