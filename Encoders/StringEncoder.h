#pragma once

#include <string>

using namespace std;

class StringEncoder {
public:
    static string encode(const string& data) {
        return to_string(data.size()) + ":" + data;
    }
};
