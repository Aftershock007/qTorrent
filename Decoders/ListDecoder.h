#pragma once

#include "IntegerDecoder.h"
#include "StringDecoder.h"

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class ListDecoder {
public:
    static string decode(const string& data, size_t& pos);

    static bool isValidBencodeList(const string& data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};

#include "DictionaryDecoder.h"

inline string ListDecoder::decode(const string& data, size_t& pos) {
    if (pos >= data.size() || data[pos] != 'l') {
        throw invalid_argument("Invalid list format");
    }
    pos++;
    string result = "[";
    bool first = true;
    while (pos < data.size() && data[pos] != 'e') {
        if (!first) {
            result += ", ";
        }
        char type = data[pos];
        if (type == 'i') {
            result += to_string(IntegerDecoder::decode(data, pos));
        } else if (type == 'l') {
            result += decode(data, pos);
        } else if (type == 'd') {
            result += DictionaryDecoder::decode(data, pos);
        } else {
            result += "'" + StringDecoder::decode(data, pos) + "'";
        }
        first = false;
    }
    if (pos >= data.size()) {
        throw invalid_argument("Invalid list format");
    }
    pos++;
    result += "]";
    return result;
}
