#pragma once
#include "Patient.h"
#include "Doctor.h"
#include "Room.h"
#include "Admission.h"
#include "MedicalRecord.h"
#include "Sorting.h"
#include "BST.h"
#include "HashTable.h"
#include "Stack.h"
#include "Queue.h"
// Coordinates managers and keeps the patient BST/hash indexes synchronized.
class HospitalSystem
{
private:
    PatientManager patients;
    DoctorManager doctors;
    RoomManager rooms;
    AdmissionManager admissions;
    MedicalRecordManager medicalRecords;
    PatientBST patientBST;
    PatientHashTable patientHashTable;
    LogStack logs;
    int nextLogID = 1;
    AdmissionQueue admissionQueue;

public:
    bool admitPatient(int admissionID, int patientID, int doctorID, int roomNumber, string admissionDate)
    {
        Patient *patient = patients.searchPatient(patientID);
        Doctor *doctor = doctors.searchDoctor(doctorID);
        Room *room = rooms.searchRoom(roomNumber);
        if (patient == nullptr || patient->isAdmitted)
        {
            return false;
        }
        if (doctor == nullptr || room == nullptr || room->isOccupied || !doctor->isAvailable)
        {
            return false;
        }
        if (admissions.searchAdmission(admissionID) != nullptr)
        {
            return false;
        }
        Admission admission(admissionID, patientID, doctorID, roomNumber, admissionDate);
        admissions.addAdmission(admission);
        patient->isAdmitted = true;
        room->isOccupied = true;
        doctor->isAvailable = false;
        room->patientID = patientID;
        recordActivity(admissionDate, "Admission",
                       "Patient " + to_string(patientID) +
                           " admitted to room " + to_string(roomNumber));
        return true;
    };
    bool dischargePatient(int admissionID, string dischargeDate)
    {
        Admission *admission = admissions.searchAdmission(admissionID);
        if (admission == nullptr || !admission->isActive)
        {
            return false;
        }
        Patient *patient = patients.searchPatient(admission->patientID);
        Doctor *doctor = doctors.searchDoctor(admission->doctorID);
        Room *room = rooms.searchRoom(admission->roomNumber);
        if (room == nullptr || patient == nullptr || doctor == nullptr)
        {
            return false;
        }
        admission->isActive = false;
        admission->dischargeDate = dischargeDate;
        patient->isAdmitted = false;
        doctor->isAvailable = true;
        room->isOccupied = false;
        room->patientID = -1;
        recordActivity(dischargeDate, "Discharge",
                       "Patient " + to_string(admission->patientID) + " discharged");
        return true;
    }
    bool addMedicalRecord(const MedicalRecord &record)
    {
        Patient *patient = patients.searchPatient(record.patientID);
        MedicalRecord *medicalRecord = medicalRecords.searchRecord(record.recordID);
        if (patient == nullptr || medicalRecord != nullptr)
        {
            return false;
        }
        medicalRecords.addRecord(record);
        return true;
    }
    void registerPatient(const Patient &patient)
    {
        if (patients.searchPatient(patient.id) != nullptr)
        {
            cout << "Patient already exists!" << endl;
            return;
        }
        patients.addPatient(patient);
        Patient *p = patients.searchPatient(patient.id);
        patientBST.insertPatient(p);
        patientHashTable.insert(p);
    }
    bool removePatient(int patientID)
    {
        Patient *p = patients.searchPatient(patientID);
        if (p == nullptr || p->isAdmitted ||
            admissions.usesPatient(patientID) || medicalRecords.usesPatient(patientID))
        {
            return false;
        }
        patientBST.removePatient(patientID);
        patientHashTable.removePatient(patientID);
        patients.deletePatient(patientID);
        return true;
    }
    bool processNextAdmission()
    {
        if (admissionQueue.isEmpty())
            return false;
        AdmissionRequest request(0, 0, 0, 0, "");
        admissionQueue.dequeue(request);
        return admitPatient(
            request.admissionID,
            request.patientID,
            request.doctorID,
            request.roomNumber,
            request.admissionDate);
    }
    // Rebuild patient indexes after loading the main linked list.
    bool loadPatients(string filename)
    {
        if (!patients.loadPatients(filename))
            return false;
        int count = patients.getPatientCount();
        Patient **arr = patients.getPatientArray();
        for (int i = 0; i < count; i++)
        {
            patientBST.insertPatient(arr[i]);
            patientHashTable.insert(arr[i]);
        }
        delete[] arr;
        return true;
    }
    bool saveDoctors(string filename)
    {
        return doctors.saveDoctors(filename);
    }
    bool loadDoctors(string filename)
    {
        return doctors.loadDoctors(filename);
    }
    void requestAdmission(const AdmissionRequest &request)
    {
        admissionQueue.enqueue(request);
    }
    void displayAdmissionQueue()
    {
        admissionQueue.displayQueue();
    }
    void displayActivityLogs()
    {
        logs.displayLogs();
    }
    void recordActivity(string date, string action, string description)
    {
        LogEntry logEntry(this->nextLogID, date, action, description);
        logs.push(logEntry);
        nextLogID++;
    }
    bool savePatients(string filename)
    {
        return patients.savePatients(filename);
    }
    Patient *searchPatientHash(int id)
    {
        return patientHashTable.search(id);
    }
    void displayHashTable()
    {
        patientHashTable.display();
    }
    void registerDoctor(const Doctor &doctor)
    {
        doctors.addDoctor(doctor);
    }
    void registerRoom(const Room &room)
    {
        rooms.addRoom(room);
    }
    void displayAdmissions()
    {
        admissions.displayAllAdmissions();
    }
    void displayRooms()
    {
        rooms.displayAllRooms();
    }
    Patient *findPatient(int id)
    {
        return patients.searchPatient(id);
    }
    Doctor *findDoctor(int id)
    {
        return doctors.searchDoctor(id);
    }
    Room *findRoom(int roomNumber)
    {
        return rooms.searchRoom(roomNumber);
    }
    Admission *findAdmission(int id)
    {
        return admissions.searchAdmission(id);
    }
    void displayPatientHistory(int patientID)
    {
        medicalRecords.displayPatientHistory(patientID);
    }
    void displayAllMedicalRecords()
    {
        medicalRecords.displayAllRecords();
    }
    void displayBSTInOrder()
    {
        patientBST.displayInOrder();
    }
    void displayBSTPreOrder()
    {
        patientBST.displayPreOrder();
    }
    void displayBSTPostOrder()
    {
        patientBST.displayPostOrder();
    }
    Patient *searchPatientBST(int id)
    {
        return patientBST.searchPatient(id);
    }
    // Save all seven CSV files after a successful change.
    bool saveAll()
    {
        bool ok = true;
        if (!patients.savePatients("patients.csv"))
            ok = false;
        if (!doctors.saveDoctors("doctors.csv"))
            ok = false;
        if (!rooms.saveRooms("rooms.csv"))
            ok = false;
        if (!admissions.saveAdmissions("admissions.csv"))
            ok = false;
        if (!medicalRecords.saveRecords("records.csv"))
            ok = false;
        if (!logs.saveLogs("logs.csv"))
            ok = false;
        if (!admissionQueue.saveQueue("queue.csv"))
            ok = false;
        return ok;
    }
    bool loadAll()
    {
        bool ok = true;
        if (fileExists("patients.csv") && !loadPatients("patients.csv"))
            ok = false;
        if (fileExists("doctors.csv") && !doctors.loadDoctors("doctors.csv"))
            ok = false;
        if (fileExists("rooms.csv") && !rooms.loadRooms("rooms.csv"))
            ok = false;
        if (fileExists("admissions.csv") && !admissions.loadAdmissions("admissions.csv"))
            ok = false;
        if (fileExists("records.csv") && !medicalRecords.loadRecords("records.csv"))
            ok = false;
        if (fileExists("logs.csv") && !logs.loadLogs("logs.csv"))
            ok = false;
        if (fileExists("queue.csv") && !admissionQueue.loadQueue("queue.csv"))
            ok = false;
        nextLogID = logs.getMaxLogID() + 1;
        return ok;
    }
    void showPatients() { patients.displayAllPatients(); }
    void showDoctors() { doctors.displayAllDoctors(); }
    void showLogDate(string date) { logs.searchByDate(date); }
    LogEntry *findLog(int id) { return logs.searchByID(id); }
    MedicalRecord *findRecord(int id) { return medicalRecords.searchRecord(id); }
    bool deleteDoctor(int id)
    {
        Doctor *d = doctors.searchDoctor(id);
        if (!d || !d->isAvailable || admissions.usesDoctor(id))
            return false;
        doctors.deleteDoctor(id);
        return true;
    }
    bool deleteRoom(int id)
    {
        Room *r = rooms.searchRoom(id);
        if (!r || r->isOccupied || admissions.usesRoom(id))
            return false;
        rooms.deleteRoom(id);
        return true;
    }
    bool deleteMedicalRecord(int id) { return medicalRecords.deleteRecord(id); }
    void showSortedPatients(bool byAge)
    {
        int n = patients.getPatientCount();
        Patient **arr = patients.getPatientArray();
        if (byAge)
            PatientAlgorithms::insertionSortByAge(arr, n);
        else
            PatientAlgorithms::insertionSortByID(arr, n);
        for (int i = 0; i < n; i++)
            cout << arr[i]->id << " | " << arr[i]->name
                 << " | Age: " << arr[i]->age << '\n';
        if (n == 0)
            cout << "No patients.\n";
        delete[] arr;
    }
    Patient *findPatientBinary(int id)
    {
        int n = patients.getPatientCount();
        Patient **arr = patients.getPatientArray();
        PatientAlgorithms::insertionSortByID(arr, n);
        Patient *found = PatientAlgorithms::binarySearch(arr, n, id);
        delete[] arr;
        return found;
    }
    void showReport()
    {
        cout << "Patients: " << patients.getPatientCount() << '\n';
        cout << "Active admissions: " << admissions.countActive() << '\n';
        cout << "Pending requests: " << admissionQueue.countRequests() << '\n';
    }
};
