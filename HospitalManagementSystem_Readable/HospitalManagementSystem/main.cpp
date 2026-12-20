#include "HospitalSystem.h"
// Text-based menu: use readInt/readText for safe input.
// Console menu and input handling.
void showPatient(const Patient *p)
{
    if (!p)
    {
        cout << "Patient not found.\n";
        return;
    }
    cout << "ID: " << p->id << " | " << p->name
         << " | Age: " << p->age << " | Admitted: " << p->isAdmitted << '\n';
}
int main()
{
    HospitalSystem hospital;
    // Read saved records at startup; refuse to overwrite invalid data.
    if (!hospital.loadAll())
    {
        cout << "Some saved data is invalid. Fix the CSV files before continuing.\n";
        return 1; // Do not overwrite damaged saved data.
    }
    try
    {
        int choice;
        do
        {
            cout << "\n===== HOSPITAL MANAGEMENT =====\n"
                 << " 1. Add patient           2. Show patients\n"
                 << " 3. Edit patient          4. Delete patient\n"
                 << " 5. Add doctor            6. Show doctors\n"
                 << " 7. Edit doctor           8. Delete doctor\n"
                 << " 9. Add room             10. Show rooms\n"
                 << "11. Edit room            12. Delete room\n"
                 << "13. Queue admission      14. Process next request\n"
                 << "15. Show queue           16. Discharge patient\n"
                 << "17. Show admissions      18. Add medical record\n"
                 << "19. Show patient history 20. Edit medical record\n"
                 << "21. Delete medical record\n"
                 << "22. Search patient (linear)\n"
                 << "23. Search patient (BST)\n"
                 << "24. Search patient (hash)\n"
                 << "25. Search patient (binary)\n"
                 << "26. Sort patients by ID  27. Sort patients by age\n"
                 << "28. Show logs            29. Find log by ID\n"
                 << "30. Find logs by date    31. Hospital summary\n"
                 << " 0. Save and exit\n";
            choice = readInt("Choice: ");
            bool changed = false;
            switch (choice)
            {
            case 1:
            {
                int id = readInt("Patient ID: ");
                if (id <= 0 || hospital.findPatient(id))
                {
                    cout << "Invalid or duplicate ID.\n";
                    break;
                }
                string name = readText("Name: ");
                int age = readInt("Age: ");
                if (age < 0 || age > 120)
                {
                    cout << "Invalid age.\n";
                    break;
                }
                string gender = readText("Gender: ");
                string phone = readText("Phone: ");
                string address = readText("Address: ");
                hospital.registerPatient(Patient(id, name, age, gender, phone, address));
                changed = true;
                break;
            }
            case 2:
                hospital.showPatients();
                break;
            case 3:
            {
                Patient *p = hospital.findPatient(readInt("Patient ID: "));
                if (!p)
                {
                    cout << "Not found.\n";
                    break;
                }
                p->name = readText("New name: ");
                int age = readInt("New age: ");
                if (age < 0 || age > 120)
                {
                    cout << "Invalid age.\n";
                    break;
                }
                p->age = age;
                p->phone = readText("New phone: ");
                p->address = readText("New address: ");
                changed = true;
                break;
            }
            case 4:
                changed = hospital.removePatient(readInt("Patient ID: "));
                cout << (changed ? "Deleted.\n" : "Cannot delete (missing, admitted, or has history).\n");
                break;
            case 5:
            {
                int id = readInt("Doctor ID: ");
                if (id <= 0 || hospital.findDoctor(id))
                {
                    cout << "Invalid or duplicate ID.\n";
                    break;
                }
                string name = readText("Name: ");
                string specialization = readText("Specialization: ");
                hospital.registerDoctor(Doctor(id, name, specialization));
                changed = true;
                break;
            }
            case 6:
                hospital.showDoctors();
                break;
            case 7:
            {
                Doctor *d = hospital.findDoctor(readInt("Doctor ID: "));
                if (!d)
                {
                    cout << "Not found.\n";
                    break;
                }
                d->name = readText("New name: ");
                d->specialization = readText("New specialization: ");
                changed = true;
                break;
            }
            case 8:
                changed = hospital.deleteDoctor(readInt("Doctor ID: "));
                cout << (changed ? "Deleted.\n" : "Cannot delete doctor.\n");
                break;
            case 9:
            {
                int id = readInt("Room number: ");
                if (id <= 0 || hospital.findRoom(id))
                {
                    cout << "Invalid or duplicate room.\n";
                    break;
                }
                hospital.registerRoom(Room(id, readText("Room type: ")));
                changed = true;
                break;
            }
            case 10:
                hospital.displayRooms();
                break;
            case 11:
            {
                Room *r = hospital.findRoom(readInt("Room number: "));
                if (!r || r->isOccupied)
                {
                    cout << "Room missing or occupied.\n";
                    break;
                }
                r->roomType = readText("New type: ");
                changed = true;
                break;
            }
            case 12:
                changed = hospital.deleteRoom(readInt("Room number: "));
                cout << (changed ? "Deleted.\n" : "Cannot delete room.\n");
                break;
            case 13:
            {
                int aid = readInt("Admission ID: ");
                int pid = readInt("Patient ID: ");
                int did = readInt("Doctor ID: ");
                int rid = readInt("Room number: ");
                if (aid <= 0 || pid <= 0 || did <= 0 || rid <= 0 ||
                    !hospital.findPatient(pid) || !hospital.findDoctor(did) || !hospital.findRoom(rid) || hospital.findAdmission(aid))
                {
                    cout << "Invalid request or missing IDs.\n";
                    break;
                }
                hospital.requestAdmission(AdmissionRequest(aid, pid, did, rid, readText("Date YYYY-MM-DD: ")));
                changed = true;
                break;
            }
            case 14:
                changed = hospital.processNextAdmission();
                cout << (changed ? "Admitted.\n" : "No valid admission processed.\n");
                if (!changed)
                    changed = true;
                break;
            case 15:
                hospital.displayAdmissionQueue();
                break;
            case 16:
            {
                int id = readInt("Admission ID: ");
                string date = readText("Discharge date: ");
                changed = hospital.dischargePatient(id, date);
                cout << (changed ? "Discharged.\n" : "Could not discharge.\n");
                break;
            }
            case 17:
                hospital.displayAdmissions();
                break;
            case 18:
            {
                int rid = readInt("Record ID: ");
                int pid = readInt("Patient ID: ");
                if (rid <= 0 || !hospital.findPatient(pid) || hospital.findRecord(rid))
                {
                    cout << "Invalid patient or record ID.\n";
                    break;
                }
                string diagnosis = readText("Diagnosis: ");
                string treatment = readText("Treatment: ");
                string notes = readText("Notes: ");
                string date = readText("Date: ");
                changed = hospital.addMedicalRecord(MedicalRecord(rid, pid, diagnosis, treatment, notes, date));
                break;
            }
            case 19:
                hospital.displayPatientHistory(readInt("Patient ID: "));
                break;
            case 20:
            {
                MedicalRecord *r = hospital.findRecord(readInt("Record ID: "));
                if (!r)
                {
                    cout << "Record not found.\n";
                    break;
                }
                r->diagnosis = readText("New diagnosis: ");
                r->treatment = readText("New treatment: ");
                r->notes = readText("New notes: ");
                changed = true;
                break;
            }
            case 21:
                changed = hospital.deleteMedicalRecord(readInt("Record ID: "));
                cout << (changed ? "Deleted.\n" : "Not found.\n");
                break;
            case 22:
                showPatient(hospital.findPatient(readInt("Patient ID: ")));
                break;
            case 23:
                showPatient(hospital.searchPatientBST(readInt("Patient ID: ")));
                break;
            case 24:
                showPatient(hospital.searchPatientHash(readInt("Patient ID: ")));
                break;
            case 25:
                showPatient(hospital.findPatientBinary(readInt("Patient ID: ")));
                break;
            case 26:
                hospital.showSortedPatients(false);
                break;
            case 27:
                hospital.showSortedPatients(true);
                break;
            case 28:
                hospital.displayActivityLogs();
                break;
            case 29:
            {
                LogEntry *l = hospital.findLog(readInt("Log ID: "));
                if (l)
                    cout << l->logID << " | " << l->date << " | " << l->action << " | " << l->description << '\n';
                else
                    cout << "Log not found.\n";
                break;
            }
            case 30:
                hospital.showLogDate(readText("Date: "));
                break;
            case 31:
                hospital.showReport();
                break;
            case 0:
                break;
            default:
                cout << "Unknown option.\n";
            }
            if (changed && !hospital.saveAll())
                cout << "Warning: could not save all data.\n";
        } while (choice != 0);
        if (!hospital.saveAll())
            cout << "Warning: saving failed.\n";
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << '\n';
        hospital.saveAll();
        return 1;
    }
    return 0;
}
