#include <windows.h>
#include <cwchar>

#define ID_EDIT_DISPLAY 2001
#define ID_BTN_BASE     3000

double g_leftValue = 0;
wchar_t g_operator = 0;
bool g_newInput = false;

#define ID_BTN_ADD    4001
#define ID_BTN_EQUAL  4002

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_COMMAND:
    {   
        // Get the control ID that sent the message
        int id = LOWORD(wParam);

        // Digit buttons (0–9)
        if (id >= ID_BTN_BASE && id <= ID_BTN_BASE + 9)
        {   
            // Determine which digit was pressed
            int digit = id - ID_BTN_BASE;

            // Get the handle of the display edit box
            HWND hEdit = GetDlgItem(hwnd, ID_EDIT_DISPLAY);

            //  Read the current display content
            wchar_t buffer[256];

            // Check whether this is a new input sequence
            if (g_newInput) {
                wcscpy_s(buffer, L""); // Clear display
                g_newInput = false;
            }
            else {
                GetWindowText(hEdit, buffer, 256);

                // If the current display is "0", clear it first
                if (wcscmp(buffer, L"0") == 0)
                {
                    buffer[0] = L'\0';
                }
            }

            // Append the pressed digit
            // Create a C-style string for the digit
            wchar_t digitStr[2];
            digitStr[0] = L'0' + digit;
            digitStr[1] = L'\0';

            wcscat_s(buffer, digitStr);
            SetWindowText(hEdit, buffer);
        }
        else if (id == ID_BTN_ADD) {
            HWND hEdit = GetDlgItem(hwnd, ID_EDIT_DISPLAY);

            wchar_t buffer[256];
            GetWindowText(hEdit, buffer, 256);

            g_leftValue = _wtof(buffer);  // Store left operand
            g_operator = L'+';            // Store operator
            g_newInput = true;            // Next input starts a new number
        }
        else if (id == ID_BTN_EQUAL) {
            HWND hEdit = GetDlgItem(hwnd, ID_EDIT_DISPLAY);

            // Prepare a C-style string
            // Used to temporarily store the value in the display
            // wchar_t represents wide characters (Unicode)
            // Maximum length is 255 characters plus null terminator
            wchar_t buffer[256];
            GetWindowText(hEdit, buffer, 256);

            // Convert string to numeric value
            // _wtof: wide-string to double
            double rightValue = _wtof(buffer);
            double result = 0;

            if (g_operator == L'+') {
                result = g_leftValue + rightValue;
            }

            swprintf_s(buffer, 256, L"%g", result);
            SetWindowText(hEdit, buffer);

            g_newInput = true;
        }
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// Program entry point
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow)
{
    const wchar_t CLASS_NAME[] = L"MyCalculatorWindow";

    // Register window class
    WNDCLASS wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    // Create main window
    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Simple Calculator",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        320, 420,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    // ===== Display edit box =====
    CreateWindow(
        L"EDIT",
        L"0",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_RIGHT,
        20, 20,
        260, 40,
        hwnd,
        (HMENU)ID_EDIT_DISPLAY,
        hInstance,
        nullptr
    );

    // Create digit buttons (0–9)
    int startX = 20;
    int startY = 80;
    int btnW = 60;
    int btnH = 40;
    int gap = 10;

    for (int i = 0; i <= 9; ++i) {
        int row, col;

        if (i == 0) {
            row = 3;
            col = 1;
        }
        else {
            row = 2 - (i - 1) / 3;
            col = (i - 1) % 3;
        }

        int x = startX + col * (btnW + gap);
        int y = startY + row * (btnH + gap);

        wchar_t text[2];
        text[0] = L'0' + i;
        text[1] = L'\0';

        CreateWindow(
            L"BUTTON",
            text,
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            x, y,
            btnW, btnH,
            hwnd,
            (HMENU)(ID_BTN_BASE + i),
            hInstance,
            nullptr
        );
    }

    int opX = startX + 3 * (btnW + gap);

    // "+" button
    CreateWindow(
        L"BUTTON",
        L"+",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        opX, startY,
        btnW, btnH,
        hwnd,
        (HMENU)ID_BTN_ADD,
        hInstance,
        nullptr
    );

    // "=" button
    CreateWindow(
        L"BUTTON",
        L"=",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        opX, startY + (btnH + gap),
        btnW, btnH,
        hwnd,
        (HMENU)ID_BTN_EQUAL,
        hInstance,
        nullptr
    );

    // Show the window
    ShowWindow(hwnd, nCmdShow);

    // Message loop
    MSG msg{};
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
