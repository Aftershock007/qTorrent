#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

using namespace std;

class IntegerDecoder {
public:
    // "i42e"   -> 42
    static long long decode(const string& bencoded, size_t& position) {
        // e.g. "42e" or "" (missing the leading 'i')
        if (position >= bencoded.size() || bencoded[position] != 'i') {
            throw invalid_argument("Invalid integer format");
        }
        size_t endPosition = bencoded.find('e', position);
        // e.g. "i42" (no closing 'e')
        if (endPosition == string::npos) {
            throw invalid_argument("Invalid integer format");
        }
        size_t digitStart = position + 1;
        bool isNegative = false;
        if (bencoded[digitStart] == '-') {
            isNegative = true;
            digitStart++;
        }
        // e.g. "ie" or "i-e" (no digits between the marker and 'e')
        if (digitStart == endPosition) {
            throw invalid_argument("Invalid integer format");
        }
        // e.g. "i03e" (leading zero) or "i-0e" (negative zero).
        // "i0e" is legal and must not be rejected here.
        if (bencoded[digitStart] == '0' && (endPosition - digitStart > 1 || isNegative)) {
            throw invalid_argument("Invalid integer format");
        }
        long long number = 0;
        for (size_t index = digitStart; index < endPosition; index++) {
            // e.g. "i4a2e" (non-digit inside the number)
            if (bencoded[index] < '0' || bencoded[index] > '9') {
                throw invalid_argument("Invalid integer format");
            }
            number = number * 10 + (bencoded[index] - '0');
        }
        position = endPosition + 1;
        return isNegative ? -number : number;
    }

    static bool isValidBencodeInteger(const string& bencoded, size_t position) {
        try {
            decode(bencoded, position);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};
