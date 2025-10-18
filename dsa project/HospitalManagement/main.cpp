#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <iostream>

// Patient structure
struct Patient {
    std::wstring name;
    int age;
    std::wstring condition;
    int severity;
    Patient(std::wstring n, int a, std::wstring c, int s) : name(n), age(a), condition(c), severity(s) {}
};

// Global variables
HINSTANCE hInst;
HWND hMainWnd, hComboBox, hPatientList, hNameInput, hAgeInput, hConditionInput, hAddButton, hViewButton;
std::vector<Patient> patients;

// Enum for window sections
enum Sections { PATIENT, DOCTOR, REPORT, EMERGENCY, APPOINTMENT };

// Function prototypes
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void CreateMainMenu(HWND);
void OpenSelectedWindow(HWND, int);
void AddPatient(HWND);
void DisplayPatientList(HWND);
void ViewSelectedPatient(HWND);

// Main function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    hInst = hInstance;

    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"HospitalManagementWindowClass";

    RegisterClass(&wc);

    hMainWnd = CreateWindowEx(0, L"HospitalManagementWindowClass", L"Hospital Management System", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 400, nullptr, nullptr, hInstance, nullptr);

    if (!hMainWnd) return 0;

    ShowWindow(hMainWnd, nCmdShow);
    UpdateWindow(hMainWnd);

    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

// Window Procedure
LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        CreateMainMenu(hwnd);
        break;

    case WM_COMMAND:
        if (HIWORD(wParam) == CBN_SELCHANGE) {
            int index = SendMessage(hComboBox, CB_GETCURSEL, 0, 0);
            OpenSelectedWindow(hwnd, index);
        }
        else if (LOWORD(wParam) == 2) {
            AddPatient(hwnd);
        }
        else if (LOWORD(wParam) == 3) {
            DisplayPatientList(hwnd);
        }
        else if (LOWORD(wParam) == 4) {
            ViewSelectedPatient(hwnd);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

// Function to create dropdown menu
void CreateMainMenu(HWND hwnd) {
    hComboBox = CreateWindow(WC_COMBOBOX, L"", CBS_DROPDOWNLIST | WS_CHILD | WS_VISIBLE | WS_VSCROLL,
        50, 50, 300, 100, hwnd, (HMENU)1, hInst, nullptr);

    SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"Patient Management");
    SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"Doctor Schedule");
    SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"Reports");
    SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"Emergency Routes");
    SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"Appointments");
}

// Function to open selected section window
void OpenSelectedWindow(HWND hwnd, int index) {
    if (index == PATIENT) {
        MessageBox(hwnd, L"Patient Management Opened", L"Info", MB_OK);

        hNameInput = CreateWindow(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER,
            50, 100, 200, 20, hwnd, nullptr, hInst, nullptr);
        hAgeInput = CreateWindow(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER,
            50, 130, 200, 20, hwnd, nullptr, hInst, nullptr);
        hConditionInput = CreateWindow(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER,
            50, 160, 200, 20, hwnd, nullptr, hInst, nullptr);

        hAddButton = CreateWindow(L"BUTTON", L"Add Patient", WS_VISIBLE | WS_CHILD,
            50, 200, 120, 30, hwnd, (HMENU)2, hInst, nullptr);
        hViewButton = CreateWindow(L"BUTTON", L"View Patients", WS_VISIBLE | WS_CHILD,
            200, 200, 120, 30, hwnd, (HMENU)3, hInst, nullptr);
    }
}

// Function to add a patient
void AddPatient(HWND hwnd) {
    wchar_t name[100], condition[100];
    wchar_t ageStr[10];

    GetWindowText(hNameInput, name, 100);
    GetWindowText(hAgeInput, ageStr, 10);
    GetWindowText(hConditionInput, condition, 100);

    int age = _wtoi(ageStr);
    patients.push_back(Patient(name, age, condition, 1));

    MessageBox(hwnd, L"Patient Added Successfully!", L"Success", MB_OK);
}

// Function to display patient list
void DisplayPatientList(HWND hwnd) {
    hPatientList = CreateWindow(WC_COMBOBOX, L"", CBS_DROPDOWNLIST | WS_CHILD | WS_VISIBLE | WS_VSCROLL,
        50, 250, 300, 100, hwnd, (HMENU)4, hInst, nullptr);

    for (const auto& p : patients) {
        SendMessage(hPatientList, CB_ADDSTRING, 0, (LPARAM)p.name.c_str());
    }
}

// Function to view selected patient
void ViewSelectedPatient(HWND hwnd) {
    int index = SendMessage(hPatientList, CB_GETCURSEL, 0, 0);
    if (index != CB_ERR) {
        std::wstring report = L"Name: " + patients[index].name + L"\nAge: " + std::to_wstring(patients[index].age) + L"\nCondition: " + patients[index].condition;
        MessageBox(hwnd, report.c_str(), L"Patient Details", MB_OK);
    }
}
