#include <windows.h>
#include "gui.h"

int main() {
    HINSTANCE hInstance = GetModuleHandle(NULL);
    int nCmdShow = SW_SHOWNORMAL;

    GUI gui(hInstance, nCmdShow);
    gui.handleMessages();

    return 0;
}
