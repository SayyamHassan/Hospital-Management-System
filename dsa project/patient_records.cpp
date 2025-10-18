#include "patient_records.h"

PatientRecords::PatientRecords() : head(nullptr) {
    initData();  // Initialize with sample data
}

PatientRecords::~PatientRecords() {
    // Clean up memory
    PatientNode* current = head;
    while (current) {
        PatientNode* toDelete = current;
        current = current->next;
        delete toDelete;
    }
}

void PatientRecords::addRecord(Patient p) {
    PatientNode* newNode = new PatientNode(p);
    if (!head) {
        head = newNode;
    } else {
        PatientNode* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void PatientRecords::displayRecords() {
    PatientNode* temp = head;
    while (temp) {
        std::cout << "Name: " << temp->data.name << ", Age: " << temp->data.age
                  << ", Condition: " << temp->data.condition << ", Severity: " << temp->data.severity << std::endl;
        temp = temp->next;
    }
}

void PatientRecords::initData() {
    // Prepopulate with some patient records
    addRecord(Patient("John Doe", 30, "Flu", 2));
    addRecord(Patient("Jane Smith", 25, "Cold", 1));
    addRecord(Patient("Alice Johnson", 40, "Broken Leg", 4));
    addRecord(Patient("Bob Brown", 50, "Heart Attack", 5));
}
