#include "doctor_schedule.h"

void DoctorSchedule::addDoctor(std::string doctor) {
    availableDoctors.push(doctor);
}

void DoctorSchedule::assignDoctor() {
    if (!availableDoctors.empty()) {
        std::cout << "Doctor assigned: " << availableDoctors.top() << std::endl;
        availableDoctors.pop();
    } else {
        std::cout << "No available doctors." << std::endl;
    }
}

void DoctorSchedule::addAvailability(std::string availability) {
    std::cout << "Doctor available at: " << availability << std::endl;
}

void DoctorSchedule::displaySchedule() {
    std::cout << "Displaying doctor schedule..." << std::endl;
    // Display the doctor schedule logic here
}
