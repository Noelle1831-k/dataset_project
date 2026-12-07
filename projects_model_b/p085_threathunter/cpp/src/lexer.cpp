#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

[[noreturn]] void fail(Status status) {
    throw status;
}

string trim(const string& text) {
    size_t begin = 0;
    while (begin < text.size() && isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }
    size_t end = text.size();
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(begin, end - begin);
}

vector<string> tokenize(const string& line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

Args parse_args(const vector<string>& tokens) {
    Args args;
    for (const string& token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || token.find('=', at + 1) != string::npos) {
            fail(Status::Syntax);
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (key.empty() || args.count(key) != 0) {
            fail(Status::BadArg);
        }
        args[key] = value;
    }
    return args;
}

string require_arg(const Args& args, const string& key) {
    auto found = args.find(key);
    if (found == args.end()) {
        fail(Status::BadArg);
    }
    return found->second;
}

void ensure_known(const Args& args, const KeySet& allowed) {
    for (const auto& item : args) {
        if (allowed.count(item.first) == 0) {
            fail(Status::BadArg);
        }
    }
}

bool digits_only(const string& raw) {
    if (raw.empty()) {
        return false;
    }
    for (char character : raw) {
        if (character < '0' || character > '9') {
            return false;
        }
    }
    return true;
}

i64 decode_int(const string& raw) {
    if (!digits_only(raw)) {
        fail(Status::BadArg);
    }
    i64 value = 0;
    for (char character : raw) {
        value = value * 10 + static_cast<i64>(character - '0');
        if (value > 1000000000000LL) {
            fail(Status::BadArg);
        }
    }
    return value;
}

i64 bounded(i64 value, i64 low, i64 high) {
    if (value < low || value > high) {
        fail(Status::BadArg);
    }
    return value;
}

bool ascii_alnum(char character) {
    return (character >= 'a' && character <= 'z') ||
           (character >= 'A' && character <= 'Z') ||
           (character >= '0' && character <= '9');
}

string decode_id(const string& raw) {
    if (raw.empty() || raw.size() > 24) {
        fail(Status::BadArg);
    }
    for (char character : raw) {
        if (!ascii_alnum(character) && character != '_' && character != '-') {
            fail(Status::BadArg);
        }
    }
    return raw;
}

string decode_text(const string& raw) {
    if (raw.empty() || raw.size() > 32) {
        fail(Status::BadArg);
    }
    for (char character : raw) {
        bool extra = character == '-' || character == '_' || character == '.' ||
                     character == ':' || character == '/' || character == '@';
        if (!ascii_alnum(character) && !extra) {
            fail(Status::BadArg);
        }
    }
    return raw;
}

}  // namespace engine
