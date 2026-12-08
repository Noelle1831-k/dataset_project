#include "common.hpp"
using namespace std;
using namespace engine;

string engine::statusCode(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::Range: return "RANGE";
    case Status::NotInit: return "NOT_INIT";
    case Status::AlreadyInit: return "ALREADY_INIT";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Dead: return "DEAD";
    case Status::Ammo: return "AMMO";
    case Status::Score: return "SCORE";
    case Status::Empty: return "EMPTY";
    case Status::Command: return "COMMAND";
    default: return "";
    }
}

Result engine::failure(Status status) { return Result{status, {}}; }

string engine::lowerCopy(const string &text) {
    string out = text;
    for (char &ch : out) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return out;
}

string engine::trimCopy(const string &text) {
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) ++first;
    size_t last = text.size();
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) --last;
    return text.substr(first, last - first);
}

bool engine::decodeInt(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty() || text.size() > 12) return false;
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') return false;
        value = value * 10 + (ch - '0');
        if (value > high) return false;
    }
    if (value < low || value > high) return false;
    out = value;
    return true;
}

bool engine::validateKeys(const map<string, string> &pairs, initializer_list<const char *> required,
                          initializer_list<const char *> optional) {
    for (const auto &entry : pairs) {
        bool allowed = false;
        for (const char *key : required) allowed = allowed || entry.first == key;
        for (const char *key : optional) allowed = allowed || entry.first == key;
        if (!allowed) return false;
    }
    for (const char *key : required) {
        if (pairs.find(key) == pairs.end()) return false;
    }
    return true;
}

Request engine::decodeRequest(const string &line) {
    Request request;
    stringstream stream(line);
    string token;
    vector<string> tokens;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty()) return request;
    request.present = true;
    request.command = tokens[0];
    for (char &ch : request.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &part = tokens[index];
        size_t split = part.find('=');
        if (split == string::npos || split == 0 || split + 1 == part.size()) {
            request.valid = false;
            return request;
        }
        string key = lowerCopy(part.substr(0, split));
        if (request.pairs.count(key) > 0) {
            request.valid = false;
            return request;
        }
        request.pairs[key] = part.substr(split + 1);
    }
    return request;
}
