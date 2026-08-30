#pragma once

#include <string>

using namespace std;

class ListEncoder {
public:
    static string encode(const string& data) {
        return "l" + data + "e";
    }
};
