#pragma once

#include <cctype>
#include <cstddef>
#include <string>
#include <vector>

using namespace std;

struct MagnetUri {
    bool isBtih = false;
    string infoHash;
    string displayName;
    vector<string> trackers;
    string length;
};

class MagnetUriParser {
    static string urlDecode(const string& text) {
        string result;
        for (size_t index = 0; index < text.size(); index++) {
            if (text[index] == '+') {
                result += ' ';
            } else if (text[index] == '%' && index + 2 < text.size() &&
                       isxdigit((unsigned char)text[index + 1]) &&
                       isxdigit((unsigned char)text[index + 2])) {
                result += (char)stoi(text.substr(index + 1, 2), nullptr, 16);
                index += 2;
            } else {
                result += text[index];
            }
        }
        return result;
    }

public:
    static MagnetUri parse(const string& uri) {
        MagnetUri magnet;
        string prefix = "magnet:?";
        if (uri.substr(0, prefix.size()) != prefix) {
            return magnet;
        }
        string query = uri.substr(prefix.size());
        size_t start = 0;
        while (start < query.size()) {
            size_t end = query.find('&', start);
            if (end == string::npos) {
                end = query.size();
            }
            string pair = query.substr(start, end - start);
            start = end + 1;
            size_t equalsPosition = pair.find('=');
            if (equalsPosition == string::npos) {
                continue;
            }
            string key = pair.substr(0, equalsPosition);
            string value = urlDecode(pair.substr(equalsPosition + 1));
            string urn = "urn:btih:";
            if (key == "xt" && !magnet.isBtih && value.substr(0, urn.size()) == urn) {
                magnet.isBtih = true;
                magnet.infoHash = value.substr(urn.size());
            } else if (key == "dn" && magnet.displayName.empty()) {
                magnet.displayName = value;
            } else if (key == "tr") {
                magnet.trackers.push_back(value);
            } else if (key == "xl" && magnet.length.empty()) {
                magnet.length = value;
            }
        }
        return magnet;
    }
};
