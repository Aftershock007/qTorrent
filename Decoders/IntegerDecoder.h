#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class IntegerDecoder {
public:
    static long long decode(const string& data, size_t& pos) {
        if (pos >= data.size() || data[pos] != 'i') {
            throw invalid_argument("Invalid integer format");
        }
        size_t end = data.find('e', pos);
        if (end == string::npos) {
            throw invalid_argument("Invalid integer format");
        }
        size_t i = pos + 1;
        bool isNegative = false;
        if (data[i] == '-') {
            isNegative = true;
            i++;
        }
        if (i == end) {
            throw invalid_argument("Invalid integer format");
        }
        if (data[i] == '0' && (end - i > 1 || isNegative)) {
            throw invalid_argument("Invalid integer format");
        }
        long long value = 0;
        while (i < end) {
            if (data[i] < '0' || data[i] > '9') {
                throw invalid_argument("Invalid integer format");
            }
            value = value * 10 + (data[i] - '0');
            i++;
        }
        pos = end + 1;
        return isNegative ? -value : value;
    }

    static bool isValidBencodeInteger(const string& data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};
