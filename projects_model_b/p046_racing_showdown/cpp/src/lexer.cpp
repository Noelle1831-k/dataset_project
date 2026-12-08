#include "common.hpp"
#include <cctype>

using namespace std;
using namespace engine;

const char *engine::statusCode(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "RANGE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Complete: return "COMPLETE";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::StateError: return "STATE";
        default: return "UNKNOWN";
    }
}

static bool validName(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool engine::lexHas(const LexLine &line, const string &key) {
    for (const auto &entry : line.pairs) {
        if (entry.first == key) {
            return true;
        }
    }
    return false;
}

Status engine::lexParse(const string &raw, LexLine &line) {
    istringstream stream(raw);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty() || parts.size() > 9 || !validName(parts[0], 64)) {
        return Status::Syntax;
    }
    line = LexLine{};
    line.command = parts[0];
    for (char &ch : line.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t i = 1; i < parts.size(); ++i) {
        const string &item = parts[i];
        size_t first = item.find('=');
        size_t last = item.rfind('=');
        if (item.size() > 64 || first == string::npos || first == 0 || first != last) {
            return Status::Syntax;
        }
        string key = item.substr(0, first);
        string value = item.substr(first + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (!validName(key, 64) || value.empty() || lexHas(line, key)) {
            return Status::Syntax;
        }
        line.pairs.emplace_back(key, value);
    }
    return Status::Ok;
}

Status engine::lexCheckKeys(const LexLine &line, const vector<string> &allowed) {
    for (const auto &entry : line.pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

Status engine::lexGetName(const LexLine &line, const string &key, bool required, string &out) {
    if (!lexHas(line, key)) {
        return required ? Status::Syntax : Status::Ok;
    }
    for (const auto &entry : line.pairs) {
        if (entry.first == key) {
            if (!validName(entry.second, 31)) {
                return Status::BadArg;
            }
            out = entry.second;
            return Status::Ok;
        }
    }
    return Status::Syntax;
}

Status engine::lexGetInt(const LexLine &line, const string &key, i64 low, i64 high,
                         bool required, i64 &out) {
    if (!lexHas(line, key)) {
        out = 0;
        return required ? Status::Syntax : Status::Ok;
    }
    for (const auto &entry : line.pairs) {
        if (entry.first != key) {
            continue;
        }
        const string &text = entry.second;
        size_t start = text[0] == '-' ? 1 : 0;
        if (start >= text.size() || text.size() > 18) {
            return Status::BadArg;
        }
        for (size_t i = start; i < text.size(); ++i) {
            if (text[i] < '0' || text[i] > '9') {
                return Status::BadArg;
            }
        }
        i64 value = strtoll(text.c_str(), nullptr, 10);
        if (value < low || value > high) {
            return Status::BadArg;
        }
        out = value;
        return Status::Ok;
    }
    return Status::Syntax;
}

Status engine::lexGetChoice(const LexLine &line, const string &key,
                            const vector<string> &choices, bool required, string &out) {
    if (!lexHas(line, key)) {
        out.clear();
        return required ? Status::Syntax : Status::Ok;
    }
    for (const auto &entry : line.pairs) {
        if (entry.first != key) {
            continue;
        }
        string upper = entry.second;
        for (char &ch : upper) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        for (const string &choice : choices) {
            string candidate = choice;
            for (char &ch : candidate) {
                ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            }
            if (candidate == upper) {
                out = choice;
                return Status::Ok;
            }
        }
        return Status::BadArg;
    }
    return Status::Syntax;
}
