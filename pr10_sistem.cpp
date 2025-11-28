
#include <iostream>
#include <windows.h>
#include <conio.h>
using namespace std;
volatile long long inc = 0;
volatile long long factorial = 1;
volatile long long pell = 0;
volatile long long pred = 0;
volatile long long beforePrev = 1;
volatile long long fibonacci = 0;
volatile int iterations[4] = { 0 };
volatile long long iterationsForMinus[4] = { 0 };
DWORD WINAPI Increment(LPVOID lpParam) {
    while (true) {
        inc++;
        iterations[0]++;
    }
    return 0;
}

DWORD WINAPI Fibonacci(LPVOID lpParam) {
    while (true) {
        fibonacci = pred + beforePrev;
        beforePrev = pred;
        pred = fibonacci;
        iterations[1]++;
        if (fibonacci > 1922337203685477580) {
            pred = 1;
            beforePrev = 0;
            fibonacci = 0;
        }
    }
    return 0;
}
DWORD WINAPI Factorial(LPVOID lpParam) {
    while (true) {
        for (int i = 1; i < 2; i++) {
            factorial *= i;
        }
        iterations[2]++;
    }
}
DWORD WINAPI Loader(LPVOID lpParam) {
    long long counter = 0;
    while (true) {
        counter++;
        iterations[3]++;
    }
}

void Print() {
    std::cout << "-15. THREAD_PRIORITY_IDLE" << std::endl;
    std::cout << "-2. THREAD_PRIORITY_LOWEST" << std::endl;
    std::cout << "-1. THREAD_PRIORITY_BELOW_NORMAL" << std::endl;
    std::cout << "0. THREAD_PRIORITY_NORMAL" << std::endl;
    std::cout << "1. THREAD_PRIORITY_ABOVE_NORMAL" << std::endl;
    std::cout << "2. THREAD_PRIORITY_HIGHEST" << std::endl;
    std::cout << "15. THREAD_PRIORITY_TIME_CRITICAL" << std::endl;
    std::cout << "Введите значение приоритета: ";
}
int main()
{
    setlocale(LC_ALL, "Rus");
    HANDLE hThreads[4];
    DWORD IDThreads[4];
    HANDLE load;
    const char* names[3] = { "Инкремент", "Фибоначчи", "Факториал" };
    hThreads[0] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Increment, NULL, NULL, &IDThreads[0]);
    hThreads[1] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Fibonacci, NULL, NULL, &IDThreads[1]);
    hThreads[2] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Factorial, NULL, NULL, &IDThreads[2]);

    if (hThreads[0] == NULL || hThreads[1] == NULL || hThreads[2] == NULL)
        return GetLastError();

    SetThreadPriority(hThreads[0], -1);
    SetThreadPriority(hThreads[1], 0);
    SetThreadPriority(hThreads[2], 1);
    bool run = true;
    while (true) {
        
        for (int i = 0; i < 3; ++i) {
            int iters = iterations[i];
            iterations[i] = 0;
            int p = GetThreadPriority(hThreads[i]);
            cout<<"Поток "<<(i+1)<<" - "<<names[i]<<", "<<iters<<" итераций, Приоритет "<<p<<endl;
        }
        cout << "1. Изменить приоритет инкремента" << endl;
        cout << "2. Изменить приоритет фибоначчи" << endl;
        cout << "3. Изменить приоритет факториала" << endl;
        cout << "4. Запустить нагрузчик" << endl;
        cout << "5. Выйти" << endl;
        int answer;
        cin >> answer;
        switch (answer) {
        case 1: {
            std::cout << "Текущий приоритет потока инкремент: " << GetThreadPriority(hThreads[0]) << std::endl;
            Print();
            std::cin >> answer;
            if (SetThreadPriority(hThreads[0], answer)) std::cout << "Приоритет изменен" << std::endl;
            else std::cout << "Такого приоритета нет" << std::endl;
            break;
        }
        case 2: {
            std::cout << "Текущий приоритет потока фибоначчи: " << GetThreadPriority(hThreads[1]) << std::endl;
            Print();
            std::cin >> answer;
            if (SetThreadPriority(hThreads[1], answer)) std::cout << "Приоритет изменен" << std::endl;
            else std::cout << "Такого приоритета нет" << std::endl;
            break;
        }
        case 3: {
            std::cout << "Текущий приоритет потока факториала: " << GetThreadPriority(hThreads[2]) << std::endl;
            Print();
            std::cin >> answer;
            if (SetThreadPriority(hThreads[2], answer)) std::cout << "Приоритет изменен" << std::endl;
            else std::cout << "Такого приоритета нет" << std::endl;
            break;
        }
        case 4: {
            hThreads[3] = CreateThread(NULL, 0, Loader, NULL, 0, &IDThreads[3]);
            SetThreadPriority(hThreads[3], THREAD_PRIORITY_TIME_CRITICAL);
            std::cout << "Поток нагрузчик создан" << std::endl;
            std::cout << "Его приоритет " << GetThreadPriority(hThreads[3]) << std::endl;
            break;
        }
        case 5:
            run = false;
            return 0;
        }
        Sleep(100);
    }
    for (int i = 0; i < 6; i++) {
        if (hThreads[i]) {
            TerminateThread(hThreads[i], 0);
            CloseHandle(hThreads[i]);
        }
    }

    return 0;
}

