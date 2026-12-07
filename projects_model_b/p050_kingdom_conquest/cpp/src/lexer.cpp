#include "common.hpp"

using namespace std;

namespace {

const engine::i64 INT_LIMIT = 1000000000;
const size_t MAX_LINE = 400;
const size_t MAX_TOKEN = 48;

bool isLetter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isKey(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!isLetter(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

void upperCase(string &text) {
    for (char &ch : text) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
}

void lowerCase(string &text) {
    for (char &ch : text) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch + 32);
        }
    }
}

}  // namespace

namespace engine {

i64 parseInt(const string &text) {
    if (text.empty() || text.size() > 24) {
        fail(Status::BadArg, "SYNTAX");
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        fail(Status::BadArg, "SYNTAX");
    }
    size_t digits = text.size() - start;
    if (digits > 18) {
        fail(Status::BadArg, "RANGE");
    }
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (!isDigit(ch)) {
            fail(Status::BadArg, "SYNTAX");
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < -INT_LIMIT || value > INT_LIMIT) {
        fail(Status::BadArg, "RANGE");
    }
    return value;
}

string parseWord(const string &text) {
    if (text.empty() || text.size() > MAX_TOKEN) {
        fail(Status::BadArg, "SYNTAX");
    }
    for (char ch : text) {
        if (!isLetter(ch) && !isDigit(ch) && ch != '_') {
            fail(Status::BadArg, "SYNTAX");
        }
    }
    string word = text;
    lowerCase(word);
    return word;
}

ParsedLine parseLine(const string &line) {
    ParsedLine result;
    size_t begin = line.find_first_not_of(" \t\r\n");
    if (begin == string::npos) {
        result.blank = true;
        return result;
    }
    size_t end = line.find_last_not_of(" \t\r\n");
    string trimmed = line.substr(begin, end - begin + 1);
    if (trimmed.size() > MAX_LINE) {
        fail(Status::BadArg, "SYNTAX");
    }
    istringstream stream(trimmed);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        result.blank = true;
        return result;
    }
    result.command = parts[0];
    upperCase(result.command);
    for (char ch : result.command) {
        if (!isLetter(ch)) {
            fail(Status::BadArg, "SYNTAX");
        }
    }
    for (size_t i = 1; i < parts.size(); ++i) {
        const string &item = parts[i];
        if (item.size() > MAX_TOKEN || item.find('=') == string::npos
            || item.find('=') != item.rfind('=')) {
            fail(Status::BadArg, "SYNTAX");
        }
        size_t split = item.find('=');
        string key = item.substr(0, split);
        string raw = item.substr(split + 1);
        lowerCase(key);
        if (!isKey(key) || raw.empty()) {
            fail(Status::BadArg, "SYNTAX");
        }
        if (result.args.find(key) != result.args.end()) {
            fail(Status::BadArg, "ARG");
        }
        result.args[key] = raw;
    }
    return result;
}

bool hasKey(const Args &args, const string &key) {
    return args.find(key) != args.end();
}

void onlyKeys(const Args &args, const vector<string> &allowed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            fail(Status::BadArg, "ARG");
        }
    }
}

i64 intArg(const Args &args, const string &key) {
    if (!hasKey(args, key)) {
        fail(Status::BadArg, "ARG");
    }
    return parseInt(args.at(key));
}

i64 optInt(const Args &args, const string &key, i64 fallback) {
    return hasKey(args, key) ? parseInt(args.at(key)) : fallback;
}

}  // namespace engine
