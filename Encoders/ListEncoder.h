#pragma once

#include <string>

using namespace std;

class ListEncoder {
public:
    static string encode(const string& encodedItems) {
        return "l" + encodedItems + "e";
    }
};
