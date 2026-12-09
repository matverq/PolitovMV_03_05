#include <iostream>
#include <Windows.h>
#include <conio.h>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    HANDLE hSemaphore;
    hSemaphore = CreateSemaphore(NULL, 2, 2, L"Local/Semaphore");

    if (hSemaphore == NULL) {
        cout << "Ошибка создания семафора";
        return GetLastError();
    }

    DWORD waitRes = WaitForSingleObject(hSemaphore, 0);
    if (waitRes == WAIT_TIMEOUT) {
        cout << "Превышение допустимого количества копий";
        Sleep(1500);
        CloseHandle(hSemaphore);
        return 1;
    }
    else if (waitRes != WAIT_OBJECT_0) {
        cout << "Ошибка ожидания семафора";
        Sleep(1500);
        CloseHandle(hSemaphore);
        return 1;
    }

    cout << "Программа запущена, для завершения нажмите любую кнопку";
    _getch();
    ReleaseSemaphore(hSemaphore, 1, 0);
    CloseHandle(hSemaphore);
    return 0;
}