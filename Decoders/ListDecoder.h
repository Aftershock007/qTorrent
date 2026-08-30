#pragma once

#include "IntegerDecoder.h"
#include "StringDecoder.h"

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class ListDecoder {
public:
    // "li42e5:hellol3:abci7eed3:cow3:moo3:numi5eee"
    //   ->  [42, 'hello', ['abc', 7], {'cow': 'moo', 'num': 5}]
    //
    // i42e                     -> 42                           IntegerDecoder
    // 5:hello                  -> 'hello'                      StringDecoder
    // l3:abci7ee               -> ['abc', 7]                   ListDecoder
    // d3:cow3:moo3:numi5ee     -> {'cow': 'moo', 'num': 5}     DictionaryDecoder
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
    // e.g. "i42e" or "d3:cow3:mooe" (missing the leading 'l')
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
    // e.g. "li1ei2e" (ran off the end before the closing 'e')
    if (pos >= data.size()) {
        throw invalid_argument("Invalid list format");
    }
    pos++;
    result += "]";
    return result;
}
