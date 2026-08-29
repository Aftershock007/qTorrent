#pragma once

#include "IntegerDecoder.h"
#include "StringDecoder.h"

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class DictionaryDecoder {
public:
    static string decode(const string& data, size_t& pos);

    static bool isValidBencodeDictionary(const string& data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};

#include "ListDecoder.h"

inline string DictionaryDecoder::decode(const string& data, size_t& pos) {
    if (pos >= data.size() || data[pos] != 'd') {
        throw invalid_argument("Invalid dictionary format");
    }
    pos++;
    string result = "{";
    bool first = true;
    while (pos < data.size() && data[pos] != 'e') {
        if (!first) {
            result += ", ";
        }
        result += "'" + StringDecoder::decode(data, pos) + "': ";
        if (pos >= data.size()) {
            throw invalid_argument("Invalid dictionary format");
        }
        char type = data[pos];
        if (type == 'i') {
            result += to_string(IntegerDecoder::decode(data, pos));
        } else if (type == 'l') {
            result += ListDecoder::decode(data, pos);
        } else if (type == 'd') {
            result += decode(data, pos);
        } else {
            result += "'" + StringDecoder::decode(data, pos) + "'";
        }
        first = false;
    }
    if (pos >= data.size()) {
        throw invalid_argument("Invalid dictionary format");
    }
    pos++;
    result += "}";
    return result;
}
