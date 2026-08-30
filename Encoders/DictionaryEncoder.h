#pragma once

#include <map>
#include <string>

#include "StringEncoder.h"

using namespace std;

class DictionaryEncoder {
public:
    static string encode(const map<string, string>& data) {
        string result = "d";
        for (const auto& [key, value] : data) {
            result += StringEncoder::encode(key);
            result += value;
        }
        result += "e";
        return result;
    }
};
