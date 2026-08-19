#include "logger.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

Logger::Logger()
{
}

Logger::~Logger()
{
    close();
}

bool Logger::open(const std::string& fileName)
{
    file.open(fileName, std::ios::app);

    return file.is_open();
}

void Logger::close()
{
    if(file.is_open())
        file.close();
}

void Logger::info(const std::string& message)
{
    write("INFO", message);
}

void Logger::warning(const std::string& message)
{
    write("WARNING", message);
}

void Logger::error(const std::string& message)
{
    write("ERROR", message);
}

void Logger::write(const std::string& level,
                   const std::string& message)
{
    std::string line =
            getCurrentDateTime() +
            " [" +
            level +
            "] " +
            message;

    if(file.is_open())
    {
        file << line << std::endl;
        file.flush();
    }

    std::cout << line << std::endl;
}

std::string Logger::getCurrentDateTime() const
{
    std::time_t now = std::time(nullptr);

    std::tm* timeInfo = std::localtime(&now);

    std::ostringstream stream;

    stream << std::put_time(timeInfo, "%Y-%m-%d %H:%M:%S");

    return stream.str();
}