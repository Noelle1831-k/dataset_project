#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::parseUint(const string &raw, i64 low, i64 high) {
    if (raw.empty()) throw EngineError(Status::Syntax);
    for (char ch : raw) {
        if (ch < '0' || ch > '9') throw EngineError(Status::Syntax);
    }
    if (raw.size() > 14) throw EngineError(Status::BadArg);
    i64 value = 0;
    for (char ch : raw) value = value * 10 + static_cast<i64>(ch - '0');
    if (value < low || value > high) throw EngineError(Status::BadArg);
    return value;
}

string engine::cleanWord(const string &raw, size_t limit) {
    if (raw.empty() || raw.size() > limit) throw EngineError(Status::BadArg);
    for (char ch : raw) {
        bool safe = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-' || ch == '.';
        if (!safe) throw EngineError(Status::BadArg);
    }
    return raw;
}

string engine::lowerAscii(const string &raw) {
    string result = raw;
    for (char &ch : result) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch + ('a' - 'A'));
    }
    return result;
}

Tokenized engine::tokenizeLine(const string &line) {
    istringstream stream(line);
    string token;
    Tokenized parsed;
    if (!(stream >> parsed.verb)) throw EngineError(Status::Syntax);
    for (char &ch : parsed.verb) ch = static_cast<char>(toupper(ch));
    while (stream >> token) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 >= token.size()) {
            throw EngineError(Status::Syntax);
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (parsed.args.count(key)) throw EngineError(Status::BadArg);
        parsed.args[key] = value;
    }
    return parsed;
}

void engine::requireKeys(const unordered_map<string, string> &args,
                         const vector<string> &allowed, size_t needed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw EngineError(Status::BadArg);
        }
    }
    if (args.size() < needed) throw EngineError(Status::BadArg);
}
