#ifndef PATIENT_RECORDS_H
#define PATIENT_RECORDS_H

#include <iostream>
#include <string>

struct Patient {
    std::string name;
    int age;
    std::string condition;
    int severity;
    Patient(std::string n, int a, std::string c, int s) : name(n), age(a), condition(c), severity(s) {}
};

struct PatientNode {
    Patient data;
    PatientNode* next;
    PatientNode(Patient p) : data(p), next(nullptr) {}
};

class PatientRecords {
private:
    PatientNode* head;

public:
    PatientRecords();
    ~PatientRecords();  // Destructor to clean up memory
    void addRecord(Patient p);
    void displayRecords();
    void initData();  // Initializes some sample data
};

#endif
