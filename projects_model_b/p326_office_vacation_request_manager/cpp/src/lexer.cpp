#include "common.hpp"

#include <cctype>
#include <set>
#include <sstream>

using namespace std;
using namespace engine;

const char *engine::status_text(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::Syntax: return "SYNTAX";
        case Status::NotFound: return "NOTFOUND";
        case Status::Duplicate: return "DUP";
        case Status::Balance: return "BALANCE";
        case Status::State: return "STATE";
        case Status::Overlap: return "OVERLAP";
        case Status::Empty: return "EMPTY";
        case Status::Limit: return "LIMIT";
        case Status::Unknown: return "UNKNOWN";
        default: return "OK";
    }
}

Tokens engine::tokenize_line(const string &line) {
    const auto first = line.find_first_not_of(" \t\r\n\f\v");
    if (first == string::npos) return Tokens{true, "", {}};
    const auto last = line.find_last_not_of(" \t\r\n\f\v");
    stringstream stream(line.substr(first, last - first + 1));
    vector<string> parts;
    string piece;
    while (stream >> piece) parts.push_back(piece);
    if (parts.size() > static_cast<size_t>(MAX_ARGS + 1)) {
        throw CommandError(Status::Syntax);
    }
    const string &command = parts.front();
    if (command.size() > 12 || command.find('=') != string::npos ||
        !all_of(command.begin(), command.end(), [](unsigned char ch) {
            return std::isalnum(ch) != 0;
        })) {
        throw CommandError(Status::Syntax);
    }
    string upper = command;
    transform(upper.begin(), upper.end(), upper.begin(),
              [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    return Tokens{false, upper, vector<string>(parts.begin() + 1, parts.end())};
}

Args engine::parse_args(const vector<string> &raw) {
    if (raw.size() > static_cast<size_t>(MAX_ARGS)) throw CommandError(Status::Syntax);
    Args args;
    for (const string &token : raw) {
        const auto split = token.find('=');
        if (split == string::npos || token.size() > 64) {
            throw CommandError(Status::Syntax);
        }
        const string key = token.substr(0, split);
        const string value = token.substr(split + 1);
        if (key.empty() || value.empty() ||
            !all_of(key.begin(), key.end(), [](unsigned char ch) {
                return ch >= 'a' && ch <= 'z';
            })) {
            throw CommandError(Status::Syntax);
        }
        if (args.find(key) != args.end()) throw CommandError(Status::Syntax);
        args.emplace(key, value);
    }
    return args;
}

void engine::require_keys(const Args &args, initializer_list<string> required,
                          initializer_list<string> optional) {
    set<string> allowed;
    for (const string &key : required) allowed.insert(key);
    for (const string &key : optional) allowed.insert(key);
    for (const auto &entry : args) {
        if (allowed.find(entry.first) == allowed.end()) throw CommandError(Status::BadArg);
    }
    for (const string &key : required) {
        if (args.find(key) == args.end()) throw CommandError(Status::BadArg);
    }
}

i64 engine::parse_i64(const string &text, i64 low, i64 high) {
    if (text.empty() || text.size() > 12 ||
        !all_of(text.begin(), text.end(), [](unsigned char ch) {
            return ch >= '0' && ch <= '9';
        })) {
        throw CommandError(Status::BadArg);
    }
    const i64 value = stoll(text);
    if (value < low || value > high) throw CommandError(Status::BadArg);
    return value;
}

bool engine::valid_text(const string &text, size_t maximum) {
    if (text.empty() || text.size() > maximum) return false;
    for (unsigned char ch : text) {
        if (!(std::isalnum(ch) || ch == '_' || ch == '-')) return false;
    }
    return true;
}

string engine::parse_text(const string &text, size_t maximum) {
    if (!valid_text(text, maximum)) throw CommandError(Status::BadArg);
    return text;
}

i64 engine::date_ordinal(i64 year, i64 month, i64 day) {
    const i64 y = year - (month <= 2 ? 1 : 0);
    const i64 era = y / 400;
    const i64 yoe = y - era * 400;
    const i64 mp = month + (month > 2 ? -3 : 9);
    const i64 doy = (153 * mp + 2) / 5 + day - 1;
    const i64 doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

i64 engine::parse_date(const string &text) {
    if (text.size() != 8 || !all_of(text.begin(), text.end(), [](unsigned char ch) {
        return ch >= '0' && ch <= '9';
    })) {
        throw CommandError(Status::BadArg);
    }
    const i64 year = stoll(text.substr(0, 4));
    const i64 month = stoll(text.substr(4, 2));
    const i64 day = stoll(text.substr(6, 2));
    if (year < 2000 || year > 2099 || month < 1 || month > 12 || day < 1) {
        throw CommandError(Status::BadArg);
    }
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    const i64 limits[12] = {31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (day > limits[month - 1]) throw CommandError(Status::BadArg);
    return date_ordinal(year, month, day);
}
