#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

#include "Decoders/DictionaryDecoder.h"
#include "Decoders/IntegerDecoder.h"
#include "Decoders/ListDecoder.h"
#include "Decoders/StringDecoder.h"
#include "Encoders/DictionaryEncoder.h"
#include "Encoders/IntegerEncoder.h"
#include "Encoders/ListEncoder.h"
#include "Encoders/StringEncoder.h"

using namespace std;

static void skipSpaces(const string& data, size_t& pos) {
    while (pos < data.size() && isspace((unsigned char)data[pos])) {
        pos++;
    }
}

static string readQuoted(const string& data, size_t& pos) {
    if (pos >= data.size() || data[pos] != '"') {
        throw invalid_argument("Expected a quoted string");
    }
    pos++;
    string result;
    while (pos < data.size() && data[pos] != '"') {
        if (data[pos] == '\\' && pos + 1 < data.size()) {
            pos++;
        }
        result += data[pos];
        pos++;
    }
    if (pos >= data.size()) {
        throw invalid_argument("Unterminated string");
    }
    pos++;
    return result;
}

static string encode(const string& data, size_t& pos) {
    skipSpaces(data, pos);
    if (pos >= data.size()) {
        throw invalid_argument("Expected a value");
    }
    if (data[pos] == '[') {
        pos++;
        string items;
        skipSpaces(data, pos);
        while (pos < data.size() && data[pos] != ']') {
            items += encode(data, pos);
            skipSpaces(data, pos);
            if (pos < data.size() && data[pos] == ',') {
                pos++;
            }
            skipSpaces(data, pos);
        }
        if (pos >= data.size()) {
            throw invalid_argument("Unterminated list");
        }
        pos++;
        return ListEncoder::encode(items);
    }
    if (data[pos] == '{') {
        pos++;
        map<string, string> entries;
        skipSpaces(data, pos);
        while (pos < data.size() && data[pos] != '}') {
            string key = readQuoted(data, pos);
            skipSpaces(data, pos);
            if (pos >= data.size() || data[pos] != ':') {
                throw invalid_argument("Expected ':' after a dictionary key");
            }
            pos++;
            entries[key] = encode(data, pos);
            skipSpaces(data, pos);
            if (pos < data.size() && data[pos] == ',') {
                pos++;
            }
            skipSpaces(data, pos);
        }
        if (pos >= data.size()) {
            throw invalid_argument("Unterminated dictionary");
        }
        pos++;
        return DictionaryEncoder::encode(entries);
    }
    if (data[pos] == '"') {
        return StringEncoder::encode(readQuoted(data, pos));
    }
    size_t start = pos;
    if (data[pos] == '-' || data[pos] == '+') {
        pos++;
    }
    while (pos < data.size() && isdigit((unsigned char)data[pos])) {
        pos++;
    }
    if (pos == start || (pos == start + 1 && !isdigit((unsigned char)data[start]))) {
        throw invalid_argument("Expected a value");
    }
    return IntegerEncoder::encode(stoll(data.substr(start, pos - start)));
}

static string decode(const string& data) {
    if (data.empty()) {
        throw invalid_argument("Nothing to decode");
    }
    size_t pos = 0;
    switch (data[0]) {
        case 'i':
            return to_string(IntegerDecoder::decode(data, pos));
        case 'l':
            return ListDecoder::decode(data, pos);
        case 'd':
            return DictionaryDecoder::decode(data, pos);
        default:
            return "'" + StringDecoder::decode(data, pos) + "'";
    }
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        size_t space = line.find(' ');
        string command = line.substr(0, space);
        string rest = space == string::npos ? "" : line.substr(space + 1);
        try {
            if (command == "DECODE") {
                cout << decode(rest) << "\n";
            } else if (command == "ENCODE") {
                size_t typeEnd = rest.find(' ');
                string type = rest.substr(0, typeEnd);
                string value = typeEnd == string::npos ? "" : rest.substr(typeEnd + 1);
                if (type == "int") {
                    cout << IntegerEncoder::encode(stoll(value)) << "\n";
                } else if (type == "str") {
                    cout << StringEncoder::encode(value) << "\n";
                } else {
                    size_t pos = 0;
                    cout << encode(value, pos) << "\n";
                }
            } else {
                cerr << "unknown command: " << command << "\n";
            }
        } catch (const exception& e) {
            cerr << "error on \"" << line << "\": " << e.what() << "\n";
        }
    }
}
