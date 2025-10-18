#ifndef DOCTOR_SCHEDULE_H
#define DOCTOR_SCHEDULE_H

#include <iostream>
#include <stack>
#include <string>

class DoctorSchedule {
private:
    std::stack<std::string> availableDoctors;

public:
    void addDoctor(std::string doctor);
    void assignDoctor();
    void addAvailability(std::string availability);  // Added method for availability
    void displaySchedule();  // Added method to display schedule
};

#endif
