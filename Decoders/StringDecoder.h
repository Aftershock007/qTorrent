#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class StringDecoder {
public:
    // "5:hello"    -> hello
    static string decode(const string& bencoded, size_t& position) {
        // e.g. "hello" or "i42e" (length must start with a digit)
        if (position >= bencoded.size() || bencoded[position] < '0' || bencoded[position] > '9') {
            throw invalid_argument("Invalid string format");
        }
        size_t colonPosition = bencoded.find(':', position);
        // e.g. "5hello" (no ':' separating length from body)
        if (colonPosition == string::npos) {
            throw invalid_argument("Invalid string format");
        }
        // e.g. "05:hello" (padded length). "0:" is legal (empty string).
        if (bencoded[position] == '0' && colonPosition - position > 1) {
            throw invalid_argument("Invalid string format");
        }
        long long length = 0;
        for (size_t index = position; index < colonPosition; index++) {
            // e.g. "5x:hello" (non-digit inside the length)
            if (bencoded[index] < '0' || bencoded[index] > '9') {
                throw invalid_argument("Invalid string format");
            }
            length = length * 10 + (bencoded[index] - '0');
            // e.g. "99999999999999:hi" (length overflows before we finish reading it)
            if (length > (long long)bencoded.size()) {
                throw invalid_argument("Invalid string format");
            }
        }
        size_t textEnd = colonPosition + 1 + length;
        // e.g. "10:hi" (declares 10 bytes, only 2 follow)
        if (textEnd > bencoded.size()) {
            throw invalid_argument("Invalid string format");
        }
        string text = bencoded.substr(colonPosition + 1, length);
        position = textEnd;
        return text;
    }

    static bool isValidBencodeString(const string& bencoded, size_t position) {
        try {
            decode(bencoded, position);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};
