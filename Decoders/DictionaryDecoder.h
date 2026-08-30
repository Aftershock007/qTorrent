#pragma once

#include "IntegerDecoder.h"
#include "StringDecoder.h"

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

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
    static string decode(string_view data, size_t& pos);

    static void decodeInto(string_view data, size_t& pos, string& out);

    static bool isValidBencodeDictionary(string_view data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};

#include "ListDecoder.h"

inline string DictionaryDecoder::decode(string_view data, size_t& pos) {
    string result;
    decodeInto(data, pos, result);
    return result;
}

inline void DictionaryDecoder::decodeInto(string_view data, size_t& pos, string& out) {
    // e.g. "li1ee" (missing the leading 'd')
    if (pos >= data.size() || data[pos] != 'd') {
        throw invalid_argument("Invalid dictionary format");
    }
    pos++;
    out += '{';
    bool first = true;
    while (pos < data.size() && data[pos] != 'e') {
        if (!first) {
            out += ", ";
        }
        out += '\'';
        StringDecoder::decodeInto(data, pos, out);
        out += "': ";
        // e.g. "d3:cow" (key parsed, but the input ends before its value)
        if (pos >= data.size()) {
            throw invalid_argument("Invalid dictionary format");
        }
        char type = data[pos];
        if (type == 'i') {
            IntegerDecoder::decodeInto(data, pos, out);
        } else if (type == 'l') {
            ListDecoder::decodeInto(data, pos, out);
        } else if (type == 'd') {
            decodeInto(data, pos, out);
        } else {
            out += '\'';
            StringDecoder::decodeInto(data, pos, out);
            out += '\'';
        }
        first = false;
    }
    // e.g. "d3:cow3:moo" (ran off the end before the closing 'e')
    if (pos >= data.size()) {
        throw invalid_argument("Invalid dictionary format");
    }
    pos++;
    out += '}';
}
