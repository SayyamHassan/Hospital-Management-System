#ifndef APPOINTMENT_SCHEDULER_H
#define APPOINTMENT_SCHEDULER_H

#include <iostream>
#include <queue>
#include <string>
#include "patient_records.h"

class AppointmentScheduler {
private:
    std::priority_queue<Patient> appointments;

public:
    void scheduleAppointment(Patient p);
    void nextAppointment();
};

#endif
