#include <windows.h>
#include <stdio.h>

#define ID_EDIT1 101
#define ID_EDIT2 102
#define ID_ADD   201
#define ID_SUB   202
#define ID_MUL   203
#define ID_DIV   204

HWND hEdit1, hEdit2;

/* รับ Event ต่าง ๆ */
LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {

    char text1[100], text2[100], resultText[100];
    double num1, num2, result;

    switch(Message) {

        case WM_CREATE:

            // ช่องกรอกตัวเลขตัวที่ 1
            hEdit1 = CreateWindow("EDIT","",
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                30,30,80,25,
                hwnd,(HMENU)ID_EDIT1,NULL,NULL);

            // ช่องกรอกตัวเลขตัวที่ 2
            hEdit2 = CreateWindow("EDIT","",
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                130,30,80,25,
                hwnd,(HMENU)ID_EDIT2,NULL,NULL);

            // ปุ่ม +
            CreateWindow("BUTTON","+",
                WS_VISIBLE | WS_CHILD,
                20,80,40,30,
                hwnd,(HMENU)ID_ADD,NULL,NULL);

            // ปุ่ม -
            CreateWindow("BUTTON","-",
                WS_VISIBLE | WS_CHILD,
                70,80,40,30,
                hwnd,(HMENU)ID_SUB,NULL,NULL);

            // ปุ่ม *
            CreateWindow("BUTTON","*",
                WS_VISIBLE | WS_CHILD,
                120,80,40,30,
                hwnd,(HMENU)ID_MUL,NULL,NULL);

            // ปุ่ม /
            CreateWindow("BUTTON","/",
                WS_VISIBLE | WS_CHILD,
                170,80,40,30,
                hwnd,(HMENU)ID_DIV,NULL,NULL);

            break;

        case WM_COMMAND:

            GetWindowText(hEdit1, text1, 100);
            GetWindowText(hEdit2, text2, 100);

            num1 = atof(text1);
            num2 = atof(text2);

            switch(LOWORD(wParam)) {

                case ID_ADD: result = num1 + num2; break;
                case ID_SUB: result = num1 - num2; break;
                case ID_MUL: result = num1 * num2; break;

                case ID_DIV:
                    if(num2 == 0){
                        MessageBox(hwnd,"Cannot divide by zero!",
                                   "Error",MB_OK);
                        return 0;
                    }
                    result = num1 / num2;
                    break;

                default:
                    return 0;
            }

            sprintf(resultText,"%f",result);
            MessageBox(hwnd,resultText,"Result",MB_OK);
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, Message, wParam, lParam);
    }

    return 0;
}

/* จุดเริ่มต้นโปรแกรม */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow) {

    WNDCLASSEX wc;
    HWND hwnd;
    MSG msg;

    memset(&wc,0,sizeof(wc));
    wc.cbSize        = sizeof(WNDCLASSEX);
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);

    // สีพื้นหลังสด ๆ (ฟ้า)
    wc.hbrBackground = CreateSolidBrush(RGB(0,200,255));

    wc.lpszClassName = "WindowClass";
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

    if(!RegisterClassEx(&wc)) {
        MessageBox(NULL,"Window Registration Failed!",
                   "Error!",MB_ICONEXCLAMATION|MB_OK);
        return 0;
    }

    hwnd = CreateWindowEx(
        0,
        "WindowClass",
        "My Calculator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, // ห้าม resize
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        250,   // width
        200,   // height
        NULL,NULL,hInstance,NULL);

    if(hwnd == NULL) {
        MessageBox(NULL,"Window Creation Failed!",
                   "Error!",MB_ICONEXCLAMATION|MB_OK);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    while(GetMessage(&msg,NULL,0,0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}