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
    static string decode(const string& bencoded, size_t& position);

    static bool isValidBencodeList(const string& bencoded, size_t position) {
        try {
            decode(bencoded, position);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};

#include "DictionaryDecoder.h"

inline string ListDecoder::decode(const string& bencoded, size_t& position) {
    // e.g. "i42e" or "d3:cow3:mooe" (missing the leading 'l')
    if (position >= bencoded.size() || bencoded[position] != 'l') {
        throw invalid_argument("Invalid list format");
    }
    position++;
    string result = "[";
    bool isFirstItem = true;
    while (position < bencoded.size() && bencoded[position] != 'e') {
        if (!isFirstItem) {
            result += ", ";
        }
        char valueType = bencoded[position];
        if (valueType == 'i') {
            result += to_string(IntegerDecoder::decode(bencoded, position));
        } else if (valueType == 'l') {
            result += decode(bencoded, position);
        } else if (valueType == 'd') {
            result += DictionaryDecoder::decode(bencoded, position);
        } else {
            result += "'" + StringDecoder::decode(bencoded, position) + "'";
        }
        isFirstItem = false;
    }
    // e.g. "li1ei2e" (ran off the end before the closing 'e')
    if (position >= bencoded.size()) {
        throw invalid_argument("Invalid list format");
    }
    position++;
    result += "]";
    return result;
}
