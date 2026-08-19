#include "FileMonitor.h"
#include "Logger.h"
#include "Utils.h"

#include <windows.h>
#include <process.h>

FileMonitor::FileMonitor(const std::string& folder,
                         const std::string& watchPattern,
                         bool watchSubdirectories,
                         Logger* logger)
{
    m_folder = folder;
    m_watchPattern = watchPattern;
    m_watchSubdirectories = watchSubdirectories;
    m_logger = logger;

    m_directoryHandle = INVALID_HANDLE_VALUE;
    m_running = false;

    m_threadHandle = nullptr;
}

FileMonitor::~FileMonitor()
{
    stop();
}

bool FileMonitor::start()
{
    if (m_running)
        return true;

    m_running = true;

    unsigned threadId = 0;

    // _beginthreadex in loc de std::thread - compatibil Windows XP.
    m_threadHandle = reinterpret_cast<HANDLE>(
            _beginthreadex(
                    nullptr,
                    0,
                    &FileMonitor::threadProc,
                    this,
                    0,
                    &threadId));

    if (!m_threadHandle)
    {
        m_running = false;

        if (m_logger)
            m_logger->error("Failed to start FileMonitor thread.");

        return false;
    }

    if (m_logger)
        m_logger->info("FileMonitor started.");

    return true;
}

void FileMonitor::stop()
{
    if (!m_running)
        return;

    m_running = false;

    if (m_directoryHandle != INVALID_HANDLE_VALUE)
    {
        CancelIo(m_directoryHandle);
        CloseHandle(m_directoryHandle);
        m_directoryHandle = INVALID_HANDLE_VALUE;
    }

    if (m_threadHandle)
    {
        WaitForSingleObject(m_threadHandle, INFINITE);
        CloseHandle(m_threadHandle);
        m_threadHandle = nullptr;
    }

    if (m_logger)
        m_logger->info("FileMonitor stopped.");
}

void FileMonitor::setCallback(Callback callback)
{
    m_callback = callback;
}

unsigned __stdcall FileMonitor::threadProc(void* param)
{
    static_cast<FileMonitor*>(param)->monitorLoop();
    return 0;
}

void FileMonitor::monitorLoop()
{
    std::wstring folder = Utils::stringToWString(m_folder);

    m_directoryHandle = CreateFileW(
            folder.c_str(),
            FILE_LIST_DIRECTORY,
            FILE_SHARE_READ |
            FILE_SHARE_WRITE |
            FILE_SHARE_DELETE,
            nullptr,
            OPEN_EXISTING,
            FILE_FLAG_BACKUP_SEMANTICS,
            nullptr);

    if (m_directoryHandle == INVALID_HANDLE_VALUE)
    {
        if (m_logger)
            m_logger->error("Cannot open watch folder: " + m_folder);

        return;
    }

    if (m_logger)
        m_logger->info("Watching folder: " + m_folder);

    BYTE buffer[8192];
    DWORD bytesReturned = 0;

    while (m_running)
    {
        BOOL success = ReadDirectoryChangesW(
                m_directoryHandle,
                buffer,
                sizeof(buffer),
                m_watchSubdirectories,
                FILE_NOTIFY_CHANGE_LAST_WRITE |
                FILE_NOTIFY_CHANGE_FILE_NAME,
                &bytesReturned,
                nullptr,
                nullptr);

        if (!success)
        {
            if (m_running && m_logger)
                m_logger->error("ReadDirectoryChangesW failed.");

            break;
        }

        FILE_NOTIFY_INFORMATION* info =
                reinterpret_cast<FILE_NOTIFY_INFORMATION*>(buffer);

        while (true)
        {
            std::wstring wFileName(
                    info->FileName,
                    info->FileNameLength / sizeof(WCHAR));

            std::string relativePath =
                    Utils::wstringToString(wFileName);

            if (m_logger)
                m_logger->info("Changed: " + relativePath);

            // extrage numele fisierului
            std::string onlyName;

            size_t pos = relativePath.find_last_of("\\/");

            if (pos == std::string::npos)
                onlyName = relativePath;
            else
                onlyName = relativePath.substr(pos + 1);

            // verifica extensia
            size_t dot = onlyName.find_last_of('.');

            if (dot != std::string::npos)
            {
                std::string extension = onlyName.substr(dot);

                if (_stricmp(extension.c_str(), ".dat") == 0)
                {
                    std::string fullPath =
                            Utils::joinPath(m_folder, relativePath);

                    if (m_logger)
                        m_logger->info("Trigger file detected: " + fullPath);

                    if (m_callback)
                        m_callback(fullPath);
                }
            }

            if (info->NextEntryOffset == 0)
                break;

            info = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(
                    reinterpret_cast<BYTE*>(info) +
                    info->NextEntryOffset);
        }
    }

    if (m_directoryHandle != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_directoryHandle);
        m_directoryHandle = INVALID_HANDLE_VALUE;
    }
}
