#include "config.h"

#include <algorithm>
#include <cctype>
#include <fstream>

std::string Config::trim(const std::string& str)
{
    size_t first = str.find_first_not_of(" \t\r\n");

    if(first == std::string::npos)
        return "";

    size_t last = str.find_last_not_of(" \t\r\n");

    return str.substr(first, last - first + 1);
}

bool Config::load(const std::string& fileName)
{
    std::ifstream file(fileName);

    if(!file.is_open())
        return false;

    values.clear();

    std::string line;

    while(std::getline(file, line))
    {
        line = trim(line);

        if(line.empty())
            continue;

        if(line[0] == ';')
            continue;

        if(line[0] == '#')
            continue;

        if(line[0] == '[')
            continue;

        size_t pos = line.find('=');

        if(pos == std::string::npos)
            continue;

        std::string key = trim(line.substr(0, pos));
        std::string value = trim(line.substr(pos + 1));

        values[key] = value;
    }

    return true;
}

bool Config::hasKey(const std::string& key) const
{
    return values.find(key) != values.end();
}

std::string Config::getString(const std::string& key) const
{
    auto it = values.find(key);

    if(it == values.end())
        return "";

    return it->second;
}

int Config::getInt(const std::string& key) const
{
    if(!hasKey(key))
        return 0;

    return std::stoi(values.at(key));
}

bool Config::getBool(const std::string& key) const
{
    if(!hasKey(key))
        return false;

    std::string value = values.at(key);

    std::transform(value.begin(),
                   value.end(),
                   value.begin(),
                   [](unsigned char c)
                   {
                       return std::tolower(c);
                   });

    return value == "true";
}