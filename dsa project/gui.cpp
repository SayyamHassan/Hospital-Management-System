#include "gui.h"
#include <sstream>
#include <window.h>
GUI::GUI(HINSTANCE hInstance, int nCmdShow) : hInstance(hInstance), nCmdShow(nCmdShow) {
    createWindow();
}

GUI::~GUI() {
    // Cleanup resources if needed
}

void GUI::createWindow() {
    WNDCLASS wc = {0};
    wc.lpfnWndProc = DefWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "SimpleGUIApp";  // Using standard char string here

    RegisterClass(&wc);

    hwnd = CreateWindowEx(0, "SimpleGUIApp", "Simple GUI App", WS_OVERLAPPEDWINDOW,
                          CW_USEDEFAULT, CW_USEDEFAULT, 500, 500,
                          NULL, NULL, hInstance, NULL);

    // Create buttons for each section
    CreateWindow("BUTTON", "Patient Records", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                 50, 50, 200, 30, hwnd, (HMENU)1, hInstance, NULL);

    CreateWindow("BUTTON", "Schedule", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                 50, 100, 200, 30, hwnd, (HMENU)2, hInstance, NULL);

    CreateWindow("BUTTON", "Emergency Routes", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                 50, 150, 200, 30, hwnd, (HMENU)3, hInstance, NULL);

    CreateWindow("BUTTON", "Doctor Schedule", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                 50, 200, 200, 30, hwnd, (HMENU)4, hInstance, NULL);

    CreateWindow("BUTTON", "Reports", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                 50, 250, 200, 30, hwnd, (HMENU)5, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
}

void GUI::handleMessages() {
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void GUI::onButtonClick(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (LOWORD(wParam)) {
        case 1:  // Patient Records
            {
                // Use a string stream to build the message
                std::stringstream patientInfo;
                PatientNode* temp = patientRecords.head;
                while (temp) {
                    patientInfo << "Name: " << temp->data.name << "\n"
                                << "Age: " << temp->data.age << "\n"
                                << "Condition: " << temp->data.condition << "\n"
                                << "Severity: " << temp->data.severity << "\n\n";
                    temp = temp->next;
                }

                // Display the patient records in a MessageBox
                MessageBox(hwnd, patientInfo.str().c_str(), "Patient Records", MB_OK);
            }
            break;
        case 2:  // Schedule
            // Implement appointment scheduling logic here
            break;
        case 3:  // Emergency Routes
            // Implement emergency routes logic here
            break;
        case 4:  // Doctor Schedule
            // Implement doctor schedule logic here
            break;
        case 5:  // Reports
            // Implement reports logic here
            break;
    }
}
