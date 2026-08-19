#pragma once

#include <string>

class Logger;

class FileLocker
{
public:

    FileLocker(int retryCount,
               int retryDelayMs,
               Logger* logger);

    bool waitUntilReleased(const std::string& file);

private:

    int m_retryCount;
    int m_retryDelayMs;

    Logger* m_logger;
};