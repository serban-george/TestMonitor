#pragma once

#include <string>
#include <unordered_map>

class Config
{
public:

    bool load(const std::string& fileName);

    bool hasKey(const std::string& key) const;

    std::string getString(const std::string& key) const;

    int getInt(const std::string& key) const;

    bool getBool(const std::string& key) const;

private:

    std::unordered_map<std::string, std::string> values;

    static std::string trim(const std::string& str);
};