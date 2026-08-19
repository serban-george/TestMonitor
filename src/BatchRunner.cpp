#include "BatchRunner.h"
#include "Logger.h"
#include "Utils.h"

#include <windows.h>

BatchRunner::BatchRunner(const std::string& batchFile,
                         Logger* logger)
{
    m_batchFile = batchFile;
    m_logger = logger;
}

bool BatchRunner::run()
{
    std::string exeDir = Utils::getExecutableDirectory();

    std::string batchPath =
            Utils::joinPath(exeDir, m_batchFile);

    if (m_logger)
        m_logger->info("Executing batch: " + batchPath);

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));

    si.cb = sizeof(si);

    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    std::string command = "\"" + batchPath + "\"";

    BOOL ok = CreateProcessA(
            nullptr,
            &command[0],
            nullptr,
            nullptr,
            FALSE,
            CREATE_NO_WINDOW,
            nullptr,
            exeDir.c_str(),
            &si,
            &pi);

    if (!ok)
    {
        if (m_logger)
            m_logger->error("CreateProcess failed.");

        return false;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

    DWORD exitCode = 0;

    GetExitCodeProcess(pi.hProcess, &exitCode);

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    if (exitCode == 0)
    {
        if (m_logger)
            m_logger->info("Batch finished successfully.");

        return true;
    }

    if (m_logger)
        m_logger->error("Batch finished with exit code: " +
                        std::to_string(exitCode));

    return false;
}