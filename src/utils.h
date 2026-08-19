#pragma once

#include <string>
#include <windows.h>

class Utils
{
public:

    static std::wstring stringToWString(const std::string& str);

    static std::string wstringToString(const std::wstring& str);

    // Returnează calea completă către executabil
    // Exemplu:
    // C:\TestMonitor\Monitor.exe
    static std::string getExecutablePath();

    // Returnează doar directorul executabilului
    // Exemplu:
    // C:\TestMonitor
    static std::string getExecutableDirectory();

    // Verifică dacă există un director
    static bool directoryExists(const std::string& path);

    // Creează un director
    static bool createDirectory(const std::string& path);

    // Concatenează două căi
    static std::string joinPath(const std::string& first,
                                const std::string& second);
};