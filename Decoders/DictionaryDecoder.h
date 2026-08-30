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
    static string decode(const string& bencoded, size_t& position);

    static bool isValidBencodeDictionary(const string& bencoded, size_t position) {
        try {
            decode(bencoded, position);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};

// See the note in ListDecoder.h: the two decoders can contain each other, so each
// includes the other after its own class is complete.
#include "ListDecoder.h"

inline string DictionaryDecoder::decode(const string& bencoded, size_t& position) {
    // e.g. "li1ee" (missing the leading 'd')
    if (position >= bencoded.size() || bencoded[position] != 'd') {
        throw invalid_argument("Invalid dictionary format");
    }
    position++;
    string result = "{";
    bool isFirstEntry = true;
    while (position < bencoded.size() && bencoded[position] != 'e') {
        if (!isFirstEntry) {
            result += ", ";
        }
        // A key is always a bencoded string.
        result += "'" + StringDecoder::decode(bencoded, position) + "': ";
        // e.g. "d3:cow" (key parsed, but the input ends before its value)
        if (position >= bencoded.size()) {
            throw invalid_argument("Invalid dictionary format");
        }
        char valueType = bencoded[position];
        if (valueType == 'i') {
            result += to_string(IntegerDecoder::decode(bencoded, position));
        } else if (valueType == 'l') {
            result += ListDecoder::decode(bencoded, position);
        } else if (valueType == 'd') {
            result += decode(bencoded, position);
        } else {
            result += "'" + StringDecoder::decode(bencoded, position) + "'";
        }
        isFirstEntry = false;
    }
    // e.g. "d3:cow3:moo" (ran off the end before the closing 'e')
    if (position >= bencoded.size()) {
        throw invalid_argument("Invalid dictionary format");
    }
    position++;
    result += "}";
    return result;
}
