#include "common.hpp"
using namespace std;
using namespace engine;

static bool upperWord(const string &word) {
    if (word.empty()) {
        return false;
    }
    for (char ch : word) {
        if (ch < 'A' || ch > 'Z') {
            return false;
        }
    }
    return true;
}

static bool validKey(const string &key) {
    bool alnum = false;
    for (char ch : key) {
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9')) {
            alnum = true;
        } else if (ch != '_') {
            return false;
        }
    }
    return alnum;
}

i64 engine::parseInt(const string &text, i64 low, i64 high) {
    if (text.empty() || text.size() > 24) {
        throw CliError("BAD_ARG");
    }
    size_t index = text[0] == '-' ? 1 : 0;
    if (index == text.size()) {
        throw CliError("BAD_ARG");
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw CliError("BAD_ARG");
        }
        int digit = ch - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            throw CliError("BAD_ARG");
        }
        value = value * 10 + digit;
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        throw CliError("BAD_ARG");
    }
    return value;
}

Line engine::tokenize(const string &line) {
    Line parsed;
    istringstream stream(line);
    string part;
    vector<string> parts;
    while (stream >> part) {
        parts.push_back(part);
    }
    if (parts.empty()) {
        parsed.blank = true;
        return parsed;
    }
    parsed.command = parts[0];
    if (!upperWord(parsed.command)) {
        throw CliError("SYNTAX");
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t at = parts[index].find('=');
        if (at == string::npos) {
            throw CliError("SYNTAX");
        }
        string key = parts[index].substr(0, at);
        string value = parts[index].substr(at + 1);
        if (key.empty() || value.empty() || !validKey(key)) {
            throw CliError("SYNTAX");
        }
        if (parsed.fields.count(key) != 0) {
            throw CliError("SYNTAX");
        }
        parsed.fields[key] = value;
    }
    return parsed;
}

void engine::permit(const Fields &fields, const vector<string> &names) {
    for (const auto &entry : fields) {
        if (find(names.begin(), names.end(), entry.first) == names.end()) {
            throw CliError("BAD_ARG");
        }
    }
}

void engine::need(const Fields &fields, const vector<string> &names) {
    for (const string &name : names) {
        if (fields.count(name) == 0) {
            throw CliError("BAD_ARG");
        }
    }
}

void engine::exact(const Fields &fields, const vector<string> &names) {
    need(fields, names);
    permit(fields, names);
}
