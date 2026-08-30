#pragma once

#include <charconv>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

using namespace std;

class IntegerDecoder {
public:
    // "i42e"   -> 42
    static long long decode(string_view data, size_t& pos) {
        // e.g. "42e" or "" (missing the leading 'i')
        if (pos >= data.size() || data[pos] != 'i') {
            throw invalid_argument("Invalid integer format");
        }
        size_t end = data.find('e', pos);
        // e.g. "i42" (no closing 'e')
        if (end == string_view::npos) {
            throw invalid_argument("Invalid integer format");
        }
        size_t i = pos + 1;
        bool isNegative = false;
        if (data[i] == '-') {
            isNegative = true;
            i++;
        }
        // e.g. "ie" or "i-e" (no digits between the marker and 'e')
        if (i == end) {
            throw invalid_argument("Invalid integer format");
        }
        // e.g. "i03e" (leading zero) or "i-0e" (negative zero).
        // "i0e" is legal and must not be rejected here.
        if (data[i] == '0' && (end - i > 1 || isNegative)) {
            throw invalid_argument("Invalid integer format");
        }
        long long value = 0;
        while (i < end) {
            // e.g. "i4a2e" (non-digit inside the number)
            if (data[i] < '0' || data[i] > '9') {
                throw invalid_argument("Invalid integer format");
            }
            value = value * 10 + (data[i] - '0');
            i++;
        }
        pos = end + 1;
        return isNegative ? -value : value;
    }

    static void decodeInto(string_view data, size_t& pos, string& out) {
        long long value = decode(data, pos);
        char digits[24];
        auto written = to_chars(digits, digits + sizeof(digits), value);
        out.append(digits, written.ptr);
    }

    static bool isValidBencodeInteger(string_view data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};
