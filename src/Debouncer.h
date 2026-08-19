#pragma once

#include <windows.h>
#include <string>
#include <functional>

// NOTA (compatibilitate Windows XP):
// Varianta initiala folosea std::thread / std::mutex / std::condition_variable.
// Pe MinGW-w64, aceste tipuri sunt implementate prin winpthreads, care la randul
// lui foloseste intern InitializeConditionVariable/SleepConditionVariableCS/
// WakeConditionVariable - functii disponibile abia din Windows Vista.
// Pe Windows XP, acest lucru duce la esec la rulare.
//
// Aici folosim direct API Win32 "clasic" (disponibil inca din Windows NT/2000):
// _beginthreadex pentru thread, CRITICAL_SECTION pentru excludere mutuala,
// si un obiect Event (CreateEvent/SetEvent/WaitForSingleObject) in loc de
// condition_variable.

class Debouncer
{
public:

    using Callback = std::function<void(const std::string&)>;

    explicit Debouncer(int delayMs);

    ~Debouncer();

    void trigger(const std::string& file,
                 Callback callback);

private:

    static unsigned __stdcall threadProc(void* param);

    void worker();

    int m_delayMs;

    HANDLE m_thread;
    HANDLE m_event;

    CRITICAL_SECTION m_cs;

    bool m_stop;
    bool m_pending;

    std::string m_lastFile;

    Callback m_callback;
};
