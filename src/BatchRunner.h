#pragma once

#include <string>

class Logger;

class BatchRunner
{
public:

    BatchRunner(const std::string& batchFile,
                Logger* logger);

    bool run();

private:

    std::string m_batchFile;

    Logger* m_logger;
};