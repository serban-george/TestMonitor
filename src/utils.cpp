#include "Utils.h"

#include <windows.h>
#include <vector>

std::string Utils::getExecutablePath()
{
    char buffer[MAX_PATH];

    DWORD length = GetModuleFileNameA(nullptr, buffer, MAX_PATH);

    if (length == 0)
        return "";

    return std::string(buffer);
}

std::string Utils::getExecutableDirectory()
{
    std::string fullPath = getExecutablePath();

    size_t pos = fullPath.find_last_of("\\/");

    if (pos == std::string::npos)
        return "";

    return fullPath.substr(0, pos);
}

bool Utils::directoryExists(const std::string& path)
{
    DWORD attributes = GetFileAttributesA(path.c_str());

    if (attributes == INVALID_FILE_ATTRIBUTES)
        return false;

    return (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

bool Utils::createDirectory(const std::string& path)
{
    if (directoryExists(path))
        return true;

    return CreateDirectoryA(path.c_str(), nullptr) != 0;
}

std::string Utils::joinPath(const std::string& first,
                            const std::string& second)
{
    if (first.empty())
        return second;

    if (second.empty())
        return first;

    if (first.back() == '\\' || first.back() == '/')
        return first + second;

    return first + "\\" + second;
}

std::wstring Utils::stringToWString(const std::string& str)
{
    if (str.empty())
        return L"";

    int size = MultiByteToWideChar(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            nullptr,
            0);

    if (size == 0)
        return L"";

    std::vector<wchar_t> buffer(size);

    MultiByteToWideChar(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            buffer.data(),
            size);

    return std::wstring(buffer.data());
}

std::string Utils::wstringToString(const std::wstring& str)
{
    if (str.empty())
        return "";

    int size = WideCharToMultiByte(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            nullptr,
            0,
            nullptr,
            nullptr);

    if (size == 0)
        return "";

    std::vector<char> buffer(size);

    WideCharToMultiByte(
            CP_UTF8,
            0,
            str.c_str(),
            -1,
            buffer.data(),
            size,
            nullptr,
            nullptr);

    return std::string(buffer.data());
}