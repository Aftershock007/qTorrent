#pragma once

#include "IntegerDecoder.h"
#include "StringDecoder.h"

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class DictionaryDecoder {
public:
    //   "d3:leni42e4:name3:bob5:filesl3:abci7ee4:infod3:sha3:abc4:tagsl1:ai2ee3:numi9eee"
    //     ->  {'len': 42, 'name': 'bob', 'files': ['abc', 7], 'info': {'sha': 'abc', 'tags': ['a', 2], 'num': 9}}
    //
    //   'len'    i42e                                  -> 42                                           IntegerDecoder
    //   'name'   3:bob                                 -> 'bob'                                        StringDecoder
    //   'files'  l3:abci7ee                            -> ['abc', 7]                                   ListDecoder
    //   'info'   d3:sha3:abc4:tagsl1:ai2ee3:numi9ee    -> {'sha': 'abc', 'tags': ['a', 2], 'num': 9}   DictionaryDecoder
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
    // e.g. "li1ee" (missing the leading 'd')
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
        // e.g. "d3:cow" (key parsed, but the input ends before its value)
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
    // e.g. "d3:cow3:moo" (ran off the end before the closing 'e')
    if (pos >= data.size()) {
        throw invalid_argument("Invalid dictionary format");
    }
    pos++;
    result += "}";
    return result;
}
