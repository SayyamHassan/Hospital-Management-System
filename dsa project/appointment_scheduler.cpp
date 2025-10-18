#include "appointment_scheduler.h"
#include <iostream>

void AppointmentScheduler::scheduleAppointment(Patient p) {
    appointments.push(p);
}

void AppointmentScheduler::nextAppointment() {
    if (!appointments.empty()) {
        Patient p = appointments.top();
        appointments.pop();
        std::cout << "Next Appointment: " << p.name << " with condition: " << p.condition << std::endl;
    } else {
        std::cout << "No appointments scheduled." << std::endl;
    }
}
