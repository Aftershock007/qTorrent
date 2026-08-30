#pragma once

#include <string>

using namespace std;

class IntegerEncoder {
public:
    static string encode(long long number) {
        return "i" + to_string(number) + "e";
    }
};
