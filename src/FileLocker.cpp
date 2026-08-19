#include "FileLocker.h"
#include "Logger.h"
#include "Utils.h"

#include <windows.h>

FileLocker::FileLocker(int retryCount,
                       int retryDelayMs,
                       Logger* logger)
{
    m_retryCount = retryCount;
    m_retryDelayMs = retryDelayMs;
    m_logger = logger;
}

bool FileLocker::waitUntilReleased(const std::string& file)
{
    std::wstring wFile = Utils::stringToWString(file);

    for (int i = 0; i < m_retryCount; i++)
    {
        HANDLE hFile = CreateFileW(
                wFile.c_str(),
                GENERIC_READ,
                0,
                nullptr,
                OPEN_EXISTING,
                FILE_ATTRIBUTE_NORMAL,
                nullptr);

        if (hFile != INVALID_HANDLE_VALUE)
        {
            CloseHandle(hFile);

            if (m_logger)
                m_logger->info("File released: " + file);

            return true;
        }

        DWORD error = GetLastError();

        if (error == ERROR_SHARING_VIOLATION)
        {
            if (m_logger)
            {
                m_logger->info(
                        "File locked, retry "
                        + std::to_string(i + 1)
                        + "/"
                        + std::to_string(m_retryCount));
            }

            Sleep(m_retryDelayMs);
            continue;
        }

        if (m_logger)
        {
            m_logger->error(
                    "Cannot open file: "
                    + file
                    + " Error="
                    + std::to_string(error));
        }

        return false;
    }

    if (m_logger)
        m_logger->error("Timeout waiting for file: " + file);

    return false;
}