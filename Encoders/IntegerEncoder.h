#pragma once

#include <string>

using namespace std;

class IntegerEncoder {
public:
    static string encode(const long long& data) {
        return "i" + to_string(data) + "e";
    }
};
