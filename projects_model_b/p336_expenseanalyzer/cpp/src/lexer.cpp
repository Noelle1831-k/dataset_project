#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool asciiNameChar(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool allDigits(const string &text, size_t start) {
    if (start >= text.size()) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return true;
}

}  // namespace

string engine::parseName(const string &text, size_t maximum, const string &label) {
    if (text.empty() || text.size() > maximum) {
        throw ProtocolError("DOMAIN");
    }
    for (char ch : text) {
        if (!asciiNameChar(ch)) {
            throw ProtocolError("DOMAIN");
        }
    }
    (void)label;
    return text;
}

i64 engine::parseInteger(const string &text, i64 low, i64 high, const string &label) {
    if (text.empty()) {
        throw ProtocolError("ARGS");
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (!allDigits(text, start)) {
        throw ProtocolError("ARGS");
    }
    i64 magnitude = 0;
    for (size_t index = start; index < text.size(); ++index) {
        int digit = text[index] - '0';
        if (magnitude > 100000000000000000LL) {
            magnitude = 100000000000000001LL;
            break;
        }
        magnitude = magnitude * 10 + digit;
    }
    i64 value = start == 1 ? -magnitude : magnitude;
    if (value < low || value > high) {
        throw ProtocolError("DOMAIN");
    }
    (void)label;
    return value;
}

void engine::requireArity(const vector<string> &args, size_t expected) {
    if (args.size() != expected) {
        throw ProtocolError("ARGS");
    }
}

bool engine::decodeLine(const string &raw, string &command, vector<string> &args) {
    args.clear();
    size_t index = 0;
    while (index < raw.size()) {
        while (index < raw.size() && isspace(static_cast<unsigned char>(raw[index]))) {
            ++index;
        }
        if (index >= raw.size()) {
            break;
        }
        size_t start = index;
        while (index < raw.size() && !isspace(static_cast<unsigned char>(raw[index]))) {
            ++index;
        }
        args.push_back(raw.substr(start, index - start));
    }
    if (args.empty()) {
        return false;
    }
    command = args.front();
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    args.erase(args.begin());
    return true;
}
