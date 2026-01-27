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
        //取出是哪个控件发的消息
        int id = LOWORD(wParam);


        if (id >= ID_BTN_BASE && id <= ID_BTN_BASE + 9)
        {   
            //算出来按的是几
            int digit = id - ID_BTN_BASE;
            // 1️⃣ 找到显示框
            HWND hEdit = GetDlgItem(hwnd, ID_EDIT_DISPLAY);

            // 2️⃣ 读当前显示内容
            wchar_t buffer[256];

            //判断 是否为新一轮输入
            if (g_newInput) {
                wcscpy_s(buffer, L""); //清空
                g_newInput = false;
            }
            else {
                GetWindowText(hEdit, buffer, 256);

                // 3️⃣ 如果当前是 "0"，先清掉
                if (wcscmp(buffer, L"0") == 0)
                {
                    buffer[0] = L'\0';
                }
            }
           
            //拼接数字
            //创建一个c-style string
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

            g_leftValue = _wtof(buffer);  // 保存左操作数
            g_operator = L'+';            // 记住运算符
            g_newInput = true;            // 下次输入是新数字
        }
        else if (id == ID_BTN_EQUAL) {
            HWND hEdit = GetDlgItem(hwnd, ID_EDIT_DISPLAY);

            //准备一个Cstyle string
            //用来暂存显示框里的数字 
            //wchar_t代表宽字符 Unicode 
            //最大能装255个字符结尾\0
            wchar_t buffer[256];
            GetWindowText(hEdit, buffer, 256);

            //把字符串转换成真正的数字
            //_wtof wide-string --> double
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


//程序入口
int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow)
{
    const wchar_t CLASS_NAME[] = L"MyCalculatorWindow";

    //注册窗口类
    WNDCLASS wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    //创建主窗口
    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"简易计算器",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        320, 420,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    // ====显示框=====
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

    //0~9按钮创建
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
            row = 2 - (i - 1)/3;
            col = (i - 1)%3;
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
    
    int opX = startX + 3*(btnW + gap);

    // " + " 按钮
    CreateWindow(
        L"BUTTON",
        L"+",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, //行为外观 visible:立刻显示
        opX, startY,
        btnW, btnH,
        hwnd,
        (HMENU)ID_BTN_ADD,
        hInstance,
        nullptr
    );
    // “=” 按钮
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





    //显示窗口
    ShowWindow(hwnd, nCmdShow);

    //消息循环
    MSG msg{};
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
