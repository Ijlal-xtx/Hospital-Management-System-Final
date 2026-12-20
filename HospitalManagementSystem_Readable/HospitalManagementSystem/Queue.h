#pragma once
#include "Common.h"
class AdmissionRequest
{
public:
    int admissionID;
    int patientID;
    int doctorID;
    int roomNumber;
    string admissionDate;
    AdmissionRequest(int admissionID, int patientID,
                     int doctorID, int roomNumber,
                     string admissionDate)
    {
        this->admissionID = admissionID;
        this->patientID = patientID;
        this->doctorID = doctorID;
        this->roomNumber = roomNumber;
        this->admissionDate = admissionDate;
    }
};
class RequestNode
{
public:
    AdmissionRequest request;
    RequestNode *next;
    RequestNode(const AdmissionRequest &r)
        : request(r), next(nullptr)
    {
    }
};
// FIFO: new admission requests join at rear and leave from front.
class AdmissionQueue
{
private:
    RequestNode *front, *rear;

public:
    AdmissionQueue()
    {
        front = rear = nullptr;
    }
    bool isEmpty()
    {
        return front == nullptr;
    }
    void enqueue(const AdmissionRequest &request)
    {
        RequestNode *newNode = new RequestNode(request);
        if (isEmpty())
        {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }
    bool dequeue(AdmissionRequest &request)
    {
        if (isEmpty())
        {
            return false;
        }
        RequestNode *temp = front;
        request = temp->request;
        front = front->next;
        if (front == nullptr)
        {
            rear = nullptr;
        }
        delete temp;
        return true;
    }
    void displayQueue()
    {
        if (isEmpty())
        {
            cout << "Admission queue is empty!" << endl;
            return;
        }
        RequestNode *temp = front;
        while (temp != nullptr)
        {
            cout << "Admission ID: "
                 << temp->request.admissionID << endl;
            cout << "Patient ID: "
                 << temp->request.patientID << endl;
            cout << "Doctor ID: "
                 << temp->request.doctorID << endl;
            cout << "Room Number: "
                 << temp->request.roomNumber << endl;
            cout << "Admission Date: "
                 << temp->request.admissionDate << endl;
            cout << "-----------------------------" << endl;
            temp = temp->next;
        }
    }
    bool saveQueue(string filename)
    {
        ofstream file(filename);
        if (!file)
            return false;
        RequestNode *temp = front;
        while (temp)
        {
            AdmissionRequest &r = temp->request;
            file << r.admissionID << ","
                 << r.patientID << ","
                 << r.doctorID << ","
                 << r.roomNumber << ","
                 << r.admissionDate << '\n';
            temp = temp->next;
        }
        file.close();
        return !file.fail();
    }
    bool loadQueue(string filename)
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
                checkFields(line, 5);
                stringstream ss(line);
                string aid, pid, did, room, date;
                getline(ss, aid, ',');
                getline(ss, pid, ',');
                getline(ss, did, ',');
                getline(ss, room, ',');
                getline(ss, date);
                enqueue(AdmissionRequest(
                    csvInt(aid), csvInt(pid), csvInt(did),
                    csvInt(room), date));
            }
        }
        catch (const exception &e)
        {
            cerr << filename << " line " << lineNumber << ": " << e.what() << '\n';
            return false;
        }
        return true;
    }
    ~AdmissionQueue()
    {
        while (front != nullptr)
        {
            RequestNode *temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
    }
    AdmissionQueue(const AdmissionQueue &) = delete;
    AdmissionQueue &operator=(const AdmissionQueue &) = delete;
    // Count requests waiting in the FIFO queue.
    int countRequests()
    {
        int count = 0;
        RequestNode *temp = front;
        while (temp != nullptr)
        {
            count++;
            temp = temp->next;
        }
        return count;
    }
};
