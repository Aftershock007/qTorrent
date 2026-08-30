#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

using namespace std;

class StringDecoder {
public:
    // "5:hello"    -> hello
    static string decode(string_view data, size_t& pos) {
        string result;
        decodeInto(data, pos, result);
        return result;
    }

    static void decodeInto(string_view data, size_t& pos, string& out) {
        // e.g. "hello" or "i42e" (length must start with a digit)
        if (pos >= data.size() || data[pos] < '0' || data[pos] > '9') {
            throw invalid_argument("Invalid string format");
        }
        size_t colon = data.find(':', pos);
        // e.g. "5hello" (no ':' separating length from body)
        if (colon == string_view::npos) {
            throw invalid_argument("Invalid string format");
        }
        // e.g. "05:hello" (padded length). "0:" is legal (empty string).
        if (data[pos] == '0' && colon - pos > 1) {
            throw invalid_argument("Invalid string format");
        }
        long long length = 0;
        size_t i = pos;
        while (i < colon) {
            // e.g. "5x:hello" (non-digit inside the length)
            if (data[i] < '0' || data[i] > '9') {
                throw invalid_argument("Invalid string format");
            }
            length = length * 10 + (data[i] - '0');
            // e.g. "99999999999999:hi" (length overflows before we finish reading it)
            if (length > (long long)data.size()) {
                throw invalid_argument("Invalid string format");
            }
            i++;
        }
        size_t end = colon + 1 + length;
        // e.g. "10:hi" (declares 10 bytes, only 2 follow)
        if (end > data.size()) {
            throw invalid_argument("Invalid string format");
        }
        out.append(data.substr(colon + 1, (size_t)length));
        pos = end;
    }

    static bool isValidBencodeString(string_view data, size_t pos) {
        try {
            decode(data, pos);
            return true;
        } catch (const invalid_argument&) {
            return false;
        }
    }
};
