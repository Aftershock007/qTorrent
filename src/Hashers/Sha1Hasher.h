#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

using namespace std;

class Sha1Hasher {
    static string pad(const string& data) {
        uint64_t bitLength = (uint64_t)data.size() * 8;
        string message = data;
        message += (char)0x80;
        while (message.size() % 64 != 56) {
            message += (char)0x00;
        }
        for (int shift = 56; shift >= 0; shift -= 8) {
            message += (char)((bitLength >> shift) & 0xFF);
        }
        return message;
    }

    static uint32_t rotateLeft(uint32_t value, int bits) {
        return (value << bits) | (value >> (32 - bits));
    }

public:
    // "abc" -> a9993e364706816aba3e25717850c26c9cd0d89d
    static string hexDigest(const string& data) {
        uint32_t hash[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
        string message = pad(data);
        for (size_t blockStart = 0; blockStart < message.size(); blockStart += 64) {
            uint32_t words[80];
            for (size_t index = 0; index < 16; index++) {
                uint32_t word = 0;
                for (size_t byte = 0; byte < 4; byte++) {
                    word = (word << 8) | (unsigned char)message[blockStart + index * 4 + byte];
                }
                words[index] = word;
            }
            for (size_t index = 16; index < 80; index++) {
                uint32_t xored =
                    words[index - 3] ^ words[index - 8] ^ words[index - 14] ^ words[index - 16];
                words[index] = rotateLeft(xored, 1);
            }
            uint32_t a = hash[0];
            uint32_t b = hash[1];
            uint32_t c = hash[2];
            uint32_t d = hash[3];
            uint32_t e = hash[4];
            for (size_t round = 0; round < 80; round++) {
                uint32_t mixed;
                uint32_t constant;
                if (round < 20) {
                    mixed = (b & c) | (~b & d);
                    constant = 0x5A827999;
                } else if (round < 40) {
                    mixed = b ^ c ^ d;
                    constant = 0x6ED9EBA1;
                } else if (round < 60) {
                    mixed = (b & c) | (b & d) | (c & d);
                    constant = 0x8F1BBCDC;
                } else {
                    mixed = b ^ c ^ d;
                    constant = 0xCA62C1D6;
                }
                uint32_t temp = rotateLeft(a, 5) + mixed + e + constant + words[round];
                e = d;
                d = c;
                c = rotateLeft(b, 30);
                b = a;
                a = temp;
            }
            hash[0] += a;
            hash[1] += b;
            hash[2] += c;
            hash[3] += d;
            hash[4] += e;
        }
        const string hexDigits = "0123456789abcdef";
        string result;
        for (size_t index = 0; index < 5; index++) {
            for (int shift = 28; shift >= 0; shift -= 4) {
                result += hexDigits[(hash[index] >> shift) & 0xF];
            }
        }
        return result;
    }
};
