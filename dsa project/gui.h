#ifndef GUI_H
#define GUI_H

#include <windows.h>   // Windows API
#include "patient_records.h"   // Your logic files
#include "appointment_scheduler.h"
#include "emergency_routes.h"
#include "doctor_schedule.h"
#include "reporting.h"


class GUI {
private:
    HINSTANCE hInstance;
    int nCmdShow;
    HWND hwnd;

    PatientRecords patientRecords;  // Include PatientRecords for displaying

public:
    GUI(HINSTANCE hInstance, int nCmdShow);
    ~GUI();
    void createWindow();
    void handleMessages();
    void onButtonClick(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
};

#endif
