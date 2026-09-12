#include <cctype>
#include <cstddef>
#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

#include "src/Decoders/DictionaryDecoder.h"
#include "src/Decoders/IntegerDecoder.h"
#include "src/Decoders/ListDecoder.h"
#include "src/Decoders/StringDecoder.h"
#include "src/Encoders/DictionaryEncoder.h"
#include "src/Encoders/IntegerEncoder.h"
#include "src/Encoders/ListEncoder.h"
#include "src/Encoders/StringEncoder.h"
#include "src/Hashers/Sha1Hasher.h"
#include "src/Magnet/MagnetUriParser.h"

using namespace std;

static void skipWhitespace(const string& text, size_t& position) {
    while (position < text.size() && isspace((unsigned char)text[position])) {
        position++;
    }
}

static string readQuotedString(const string& text, size_t& position) {
    if (position >= text.size() || text[position] != '"') {
        throw invalid_argument("Expected a quoted string");
    }
    position++;
    string result;
    while (position < text.size() && text[position] != '"') {
        if (text[position] == '\\' && position + 1 < text.size()) {
            position++;
        }
        result += text[position];
        position++;
    }
    if (position >= text.size()) {
        throw invalid_argument("Unterminated string");
    }
    position++;
    return result;
}

static string encodeValue(const string& text, size_t& position) {
    skipWhitespace(text, position);
    if (position >= text.size()) {
        throw invalid_argument("Expected a value");
    }
    if (text[position] == '[') {
        position++;
        string encodedItems;
        skipWhitespace(text, position);
        while (position < text.size() && text[position] != ']') {
            encodedItems += encodeValue(text, position);
            skipWhitespace(text, position);
            if (position < text.size() && text[position] == ',') {
                position++;
            }
            skipWhitespace(text, position);
        }
        if (position >= text.size()) {
            throw invalid_argument("Unterminated list");
        }
        position++;
        return ListEncoder::encode(encodedItems);
    }
    if (text[position] == '{') {
        position++;
        map<string, string> encodedEntries;
        skipWhitespace(text, position);
        while (position < text.size() && text[position] != '}') {
            string key = readQuotedString(text, position);
            skipWhitespace(text, position);
            if (position >= text.size() || text[position] != ':') {
                throw invalid_argument("Expected ':' after a dictionary key");
            }
            position++;
            encodedEntries[key] = encodeValue(text, position);
            skipWhitespace(text, position);
            if (position < text.size() && text[position] == ',') {
                position++;
            }
            skipWhitespace(text, position);
        }
        if (position >= text.size()) {
            throw invalid_argument("Unterminated dictionary");
        }
        position++;
        return DictionaryEncoder::encode(encodedEntries);
    }
    if (text[position] == '"') {
        return StringEncoder::encode(readQuotedString(text, position));
    }
    size_t numberStart = position;
    if (text[position] == '-' || text[position] == '+') {
        position++;
    }
    while (position < text.size() && isdigit((unsigned char)text[position])) {
        position++;
    }
    if (position == numberStart ||
        (position == numberStart + 1 && !isdigit((unsigned char)text[numberStart]))) {
        throw invalid_argument("Expected a value");
    }
    return IntegerEncoder::encode(stoll(text.substr(numberStart, position - numberStart)));
}

static string decodeValue(const string& bencoded) {
    if (bencoded.empty()) {
        throw invalid_argument("Nothing to decode");
    }
    size_t position = 0;
    switch (bencoded[0]) {
        case 'i':
            return to_string(IntegerDecoder::decode(bencoded, position));
        case 'l':
            return ListDecoder::decode(bencoded, position);
        case 'd':
            return DictionaryDecoder::decode(bencoded, position);
        default:
            return "'" + StringDecoder::decode(bencoded, position) + "'";
    }
}

static string valueOrNone(const string& value) {
    return value.empty() ? "(none)" : value;
}

static string describeMagnet(const string& uri) {
    MagnetUri magnet = MagnetUriParser::parse(uri);
    if (!magnet.isBtih) {
        return "ERR not a btih magnet";
    }
    string trackers;
    for (size_t index = 0; index < magnet.trackers.size(); index++) {
        if (index > 0) {
            trackers += ",";
        }
        trackers += magnet.trackers[index];
    }
    string result = "infohash=" + magnet.infoHash + "\n";
    result += "display_name=" + valueOrNone(magnet.displayName) + "\n";
    result += "trackers=" + valueOrNone(trackers) + "\n";
    result += "length=" + valueOrNone(magnet.length);
    return result;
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
        size_t spacePosition = line.find(' ');
        string command = line.substr(0, spacePosition);
        string argument = spacePosition == string::npos ? "" : line.substr(spacePosition + 1);
        try {
            if (command == "DECODE") {
                cout << decodeValue(argument) << "\n";
            } else if (command == "ENCODE") {
                size_t typeEndPosition = argument.find(' ');
                string valueType = argument.substr(0, typeEndPosition);
                string value =
                    typeEndPosition == string::npos ? "" : argument.substr(typeEndPosition + 1);
                if (valueType == "int") {
                    cout << IntegerEncoder::encode(stoll(value)) << "\n";
                } else if (valueType == "str") {
                    cout << StringEncoder::encode(value) << "\n";
                } else {
                    size_t position = 0;
                    cout << encodeValue(value, position) << "\n";
                }
            } else if (line.substr(0, 7) == "magnet:") {
                cout << describeMagnet(line) << "\n";
            } else if (line[0] == 'd') {
                cout << Sha1Hasher::hexDigest(line) << "\n";
            } else {
                cerr << "unknown command: " << command << "\n";
            }
        } catch (const exception& e) {
            cerr << "error on \"" << line << "\": " << e.what() << "\n";
        }
    }
}
