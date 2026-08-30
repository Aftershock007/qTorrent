#pragma once

#include <map>
#include <string>

#include "StringEncoder.h"

using namespace std;

class DictionaryEncoder {
public:
    static string encode(const map<string, string>& encodedEntries) {
        string result = "d";
        for (const auto& entry : encodedEntries) {
            result += StringEncoder::encode(entry.first);
            result += entry.second;
        }
        result += "e";
        return result;
    }
};
