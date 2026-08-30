#pragma once

#include <string>

using namespace std;

class StringEncoder {
public:
    static string encode(const string& text) {
        return to_string(text.size()) + ":" + text;
    }
};
