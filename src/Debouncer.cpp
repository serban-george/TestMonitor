#include "Debouncer.h"

#include <process.h>

Debouncer::Debouncer(int delayMs)
{
    m_delayMs = delayMs;

    m_stop = false;
    m_pending = false;

    InitializeCriticalSection(&m_cs);

    // Event auto-reset, initial nesemnalat
    m_event = CreateEventA(nullptr, FALSE, FALSE, nullptr);

    // _beginthreadex (in loc de std::thread) - varianta corecta pentru un
    // thread care foloseste functii din CRT, functioneaza identic pe XP.
    unsigned threadId = 0;

    m_thread = reinterpret_cast<HANDLE>(
            _beginthreadex(
                    nullptr,
                    0,
                    &Debouncer::threadProc,
                    this,
                    0,
                    &threadId));
}

Debouncer::~Debouncer()
{
    EnterCriticalSection(&m_cs);
    m_stop = true;
    LeaveCriticalSection(&m_cs);

    // trezeste thread-ul indiferent in ce faza de asteptare se afla
    SetEvent(m_event);

    if (m_thread)
    {
        WaitForSingleObject(m_thread, INFINITE);
        CloseHandle(m_thread);
        m_thread = nullptr;
    }

    CloseHandle(m_event);
    DeleteCriticalSection(&m_cs);
}

void Debouncer::trigger(const std::string& file,
                        Callback callback)
{
    EnterCriticalSection(&m_cs);

    m_lastFile = file;
    m_callback = callback;
    m_pending = true;

    LeaveCriticalSection(&m_cs);

    SetEvent(m_event);
}

unsigned __stdcall Debouncer::threadProc(void* param)
{
    static_cast<Debouncer*>(param)->worker();
    return 0;
}

void Debouncer::worker()
{
    while (true)
    {
        // asteapta primul semnal (trigger sau stop)
        WaitForSingleObject(m_event, INFINITE);

        EnterCriticalSection(&m_cs);
        bool stop = m_stop;
        LeaveCriticalSection(&m_cs);

        if (stop)
            break;

        // fereastra de debounce: cat timp mai vin trigger-e inainte de
        // expirarea delay-ului, o luam de la capat
        while (true)
        {
            DWORD result = WaitForSingleObject(m_event, m_delayMs);

            EnterCriticalSection(&m_cs);
            stop = m_stop;
            LeaveCriticalSection(&m_cs);

            if (stop)
                return;

            if (result == WAIT_OBJECT_0)
            {
                // a mai venit un trigger - resetam fereastra de asteptare
                continue;
            }

            // timeout fara alt trigger -> debounce expirat
            break;
        }

        EnterCriticalSection(&m_cs);
        m_pending = false;
        Callback cb = m_callback;
        std::string file = m_lastFile;
        LeaveCriticalSection(&m_cs);

        if (cb)
            cb(file);
    }
}
