#pragma once

#include <windows.h>
#include <string>
#include <functional>
#include <atomic>

class Logger;

class FileMonitor
{
public:

    using Callback = std::function<void(const std::string&)>;

    FileMonitor(const std::string& folder,
                const std::string& watchPattern,
                bool watchSubdirectories,
                Logger* logger);

    ~FileMonitor();

    bool start();

    void stop();

    void setCallback(Callback callback);

private:

    std::string m_folder;
    std::string m_watchPattern;

    bool m_watchSubdirectories;

    Logger* m_logger;

    Callback m_callback;

    HANDLE m_directoryHandle;

    std::atomic<bool> m_running;

    // NOTA (compatibilitate Windows XP):
    // Inlocuit std::thread cu HANDLE + _beginthreadex (vezi FileMonitor.cpp).
    // std::thread necesita winpthreads, a carui implementare de
    // condition_variable/mutex apeleaza API-uri disponibile doar din Vista+.
    // std::atomic<bool> ramane neschimbat: e implementat prin instructiuni
    // atomice ale compilatorului/CPU, nu are nicio dependenta de API-uri
    // Windows, deci este compatibil XP fara probleme.
    HANDLE m_threadHandle;

    static unsigned __stdcall threadProc(void* param);

    void monitorLoop();
};
