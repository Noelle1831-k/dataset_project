#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::validIdentity(const string &text) {
    if (text.size() < 1 || text.size() > 32) return false;
    for (char ch : text) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (!isalnum(uc) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool engine::validColumn(const string &text) {
    if (text.size() < 1 || text.size() > 16) return false;
    if (!isalpha(static_cast<unsigned char>(text[0]))) return false;
    for (char ch : text) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (!isalnum(uc) && ch != '_') return false;
    }
    return true;
}

i64 engine::decodeInt(const string &text) {
    if (text.empty()) fail("ARG");
    size_t pos = 0;
    if (text[0] == '-') pos = 1;
    if (pos == text.size()) fail("ARG");
    for (size_t i = pos; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) fail("ARG");
    }
    errno = 0;
    char *end = nullptr;
    long long value = strtoll(text.c_str(), &end, 10);
    if (errno != 0 || end == nullptr || *end != '\0') fail("ARG");
    if (value < -INT_LIMIT || value > INT_LIMIT) fail("ARG");
    return static_cast<i64>(value);
}

vector<string> engine::decodeList(const string &text, size_t limit) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t comma = text.find(',', start);
        string part = text.substr(start, comma == string::npos ? string::npos : comma - start);
        if (part.empty()) fail("ARG");
        parts.push_back(part);
        if (comma == string::npos) break;
        start = comma + 1;
        if (parts.size() >= limit) {
            if (start <= text.size() && text.find(',', start) != string::npos) fail("ARG");
        }
    }
    if (parts.size() > limit) fail("ARG");
    return parts;
}

vector<i64> engine::decodeRow(const string &text, size_t width) {
    vector<string> parts = decodeList(text, MAX_COLUMNS);
    if (width == 0 || parts.size() != width) fail("ARG");
    vector<i64> values;
    for (const string &part : parts) values.push_back(decodeInt(part));
    return values;
}

void engine::requireKeys(const Params &params, initializer_list<const char *> required,
                         initializer_list<const char *> optional) {
    set<string> allowed;
    for (const char *key : required) allowed.insert(key);
    for (const char *key : optional) allowed.insert(key);
    for (const auto &entry : params) {
        if (allowed.count(entry.first) == 0) fail("SYNTAX");
    }
    for (const char *key : required) {
        if (params.count(key) == 0) fail("SYNTAX");
    }
}

ParsedLine engine::tokenize(const string &line) {
    istringstream stream(line);
    string command;
    if (!(stream >> command)) return ParsedLine{};
    if (command.empty()) fail("SYNTAX");
    for (char ch : command) {
        if (!isalpha(static_cast<unsigned char>(ch))) fail("SYNTAX");
    }
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    Params params;
    string item;
    while (stream >> item) {
        size_t equals = item.find('=');
        if (equals == string::npos || item.find('=', equals + 1) != string::npos) fail("SYNTAX");
        string key = item.substr(0, equals);
        string value = item.substr(equals + 1);
        if (key.empty() || value.empty() || params.count(key) != 0) fail("SYNTAX");
        params.emplace(std::move(key), std::move(value));
    }
    return ParsedLine{std::move(command), std::move(params)};
}
