#pragma once

#include <string>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>
#include <functional>

namespace utils
{
    inline std::string trim(const std::string &s)
    {
        std::string result = s;
        auto notSpace = [](int ch)
        { return !std::isspace(ch); };
        result.erase(result.begin(), std::find_if(result.begin(), result.end(), notSpace));
        result.erase(std::find_if(result.rbegin(), result.rend(), notSpace).base(), result.end());
        return result;
    }

    inline std::string toLower(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
                       { return std::tolower(c); });
        return s;
    }

    inline std::string hashPassword(const std::string &password)
    {
        // Simple non-cryptographic hashing for demonstration purposes
        std::hash<std::string> hasher;
        auto value = hasher(password);
        std::ostringstream oss;
        oss << std::hex << value;
        return oss.str();
    }

    inline bool parseDateTime(const std::string &dateTimeStr, std::tm &outTm)
    {
        // Expected formats: YYYYMMDD or YYYYMMDDHHMM
        if (dateTimeStr.size() != 8 && dateTimeStr.size() != 12)
            return false;
        std::istringstream iss;
        if (dateTimeStr.size() == 8)
        {
            iss.str(dateTimeStr);
            iss >> std::get_time(&outTm, "%Y%m%d");
            outTm.tm_hour = 23;
            outTm.tm_min = 59;
            outTm.tm_sec = 0;
            return !iss.fail();
        }
        iss.str(dateTimeStr);
        iss >> std::get_time(&outTm, "%Y%m%d%H%M");
        outTm.tm_sec = 0;
        return !iss.fail();
    }

    inline std::string formatDateTime(const std::tm &tm)
    {
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M");
        return oss.str();
    }

    inline std::time_t to_time_t_utc(std::tm tm)
    {
        // interpret tm as local time and convert to time_t
        auto tt = std::mktime(&tm);
        return tt;
    }

    inline std::tm from_time_t(std::time_t t)
    {
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        return tm;
    }

    inline std::string safeGetline(const std::string &prompt)
    {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);
        return trim(input);
    }
}