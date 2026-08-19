#pragma once

#include <fstream>
#include <string>

class Logger
{
public:

    Logger();
    ~Logger();

    bool open(const std::string& fileName);

    void close();

    void info(const std::string& message);

    void warning(const std::string& message);

    void error(const std::string& message);

private:

    std::ofstream file;

    void write(const std::string& level,
               const std::string& message);

    std::string getCurrentDateTime() const;
};