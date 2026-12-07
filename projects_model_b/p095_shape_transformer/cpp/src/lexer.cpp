#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trimText(const string &line) {
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) {
        ++first;
    }
    size_t last = line.size();
    while (last > first && isspace(static_cast<unsigned char>(line[last - 1]))) {
        --last;
    }
    return line.substr(first, last - first);
}

bool knownCommand(const string &name) {
    static const set<string> commands = {
        "REGISTER", "TRANSFORM", "REMOVE", "ROLLBACK",
        "INSPECT", "FILTER", "REPORT", "EXIT", "QUIT"
    };
    return commands.find(name) != commands.end();
}

}  // namespace

Status engine::parseInteger(const string &raw, i64 low, i64 high, i64 &out) {
    if (raw.empty() || raw.size() > 19) {
        return Status::BadArg;
    }
    size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) {
        return Status::BadArg;
    }
    for (size_t i = start; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i]))) {
            return Status::BadArg;
        }
    }
    try {
        i64 value = stoll(raw);
        if (value < low || value > high) {
            return Status::BadArg;
        }
        out = value;
        return Status::Ok;
    } catch (const exception &) {
        return Status::BadArg;
    }
}

Status engine::parseLine(const string &line, Command &out, string &error) {
    const string text = trimText(line);
    if (text.empty()) {
        return Status::Empty;
    }
    istringstream input(text);
    string token;
    input >> token;
    for (char &letter : token) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    if (!knownCommand(token)) {
        error = "CMD";
        return Status::BadArg;
    }
    out.name = token;
    out.args.clear();
    while (input >> token) {
        const size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == token.size() ||
            token.find('=', equal + 1) != string::npos) {
            error = "SYNTAX";
            return Status::BadArg;
        }
        string key = token.substr(0, equal);
        for (char &letter : key) {
            letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));
        }
        if (out.args.count(key) != 0) {
            error = "SYNTAX";
            return Status::BadArg;
        }
        out.args[key] = token.substr(equal + 1);
    }
    return Status::Ok;
}

Status engine::requireKeys(const Args &args, const vector<string> &allowed,
                           const vector<string> &required, string &error) {
    for (const auto &item : args) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            error = "ARG";
            return Status::BadArg;
        }
    }
    for (const auto &key : required) {
        if (args.count(key) == 0) {
            error = "ARG";
            return Status::BadArg;
        }
    }
    return Status::Ok;
}
