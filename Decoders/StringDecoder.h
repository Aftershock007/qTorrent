#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class StringDecoder {
public:
    static string decode(const string& data, size_t& pos) {
        if (pos >= data.size() || data[pos] < '0' || data[pos] > '9') {
            throw invalid_argument("Invalid string format");
        }
        size_t colon = data.find(':', pos);
        if (colon == string::npos) {
            throw invalid_argument("Invalid string format");
        }
        if (data[pos] == '0' && colon - pos > 1) {
            throw invalid_argument("Invalid string format");
        }
        long long length = 0;
        size_t i = pos;
        while (i < colon) {
            if (data[i] < '0' || data[i] > '9') {
                throw invalid_argument("Invalid string format");
            }
            length = length * 10 + (data[i] - '0');
            if (length > (long long)data.size()) {
                throw invalid_argument("Invalid string format");
            }
            i++;
        }
        size_t end = colon + 1 + length;
        if (end > data.size()) {
            throw invalid_argument("Invalid string format");
        }
        string value = data.substr(colon + 1, length);
        pos = end;
        return value;
    }

    static bool isValidBencodeString(const string& data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};
