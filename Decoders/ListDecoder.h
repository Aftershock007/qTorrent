#pragma once

#include "IntegerDecoder.h"
#include "StringDecoder.h"

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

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
    static string decode(string_view data, size_t& pos);

    static void decodeInto(string_view data, size_t& pos, string& out);

    static bool isValidBencodeList(string_view data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};

#include "DictionaryDecoder.h"

inline string ListDecoder::decode(string_view data, size_t& pos) {
    string result;
    decodeInto(data, pos, result);
    return result;
}

inline void ListDecoder::decodeInto(string_view data, size_t& pos, string& out) {
    // e.g. "i42e" or "d3:cow3:mooe" (missing the leading 'l')
    if (pos >= data.size() || data[pos] != 'l') {
        throw invalid_argument("Invalid list format");
    }
    pos++;
    out += '[';
    bool first = true;
    while (pos < data.size() && data[pos] != 'e') {
        if (!first) {
            out += ", ";
        }
        char type = data[pos];
        if (type == 'i') {
            IntegerDecoder::decodeInto(data, pos, out);
        } else if (type == 'l') {
            decodeInto(data, pos, out);
        } else if (type == 'd') {
            DictionaryDecoder::decodeInto(data, pos, out);
        } else {
            out += '\'';
            StringDecoder::decodeInto(data, pos, out);
            out += '\'';
        }
        first = false;
    }
    // e.g. "li1ei2e" (ran off the end before the closing 'e')
    if (pos >= data.size()) {
        throw invalid_argument("Invalid list format");
    }
    pos++;
    out += ']';
}
