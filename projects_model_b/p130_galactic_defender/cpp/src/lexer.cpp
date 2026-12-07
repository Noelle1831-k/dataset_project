#include "common.hpp"

#include <cctype>

using namespace std;

namespace engine {

const char *status_text(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotReady: return "NOT_READY";
        case Status::PilotDown: return "PILOT_DOWN";
        case Status::SectorCleared: return "SECTOR_CLEARED";
        case Status::Syntax: return "SYNTAX";
        case Status::Unknown: return "UNKNOWN_CMD";
    }
    return "BAD_ARG";
}

string pilot_state_text(PilotState state) {
    return state == PilotState::Active ? "ACTIVE" : "DOWN";
}

string sector_state_text(SectorState state) {
    return state == SectorState::Open ? "OPEN" : "CLEARED";
}

static bool ascii_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool id_char(char ch) {
    return ascii_letter(ch) || ascii_digit(ch) || ch == '_' || ch == '-';
}

Status lex_split_line(const string &line, string &command, Fields &fields,
                      bool &blank) {
    blank = false;
    fields.clear();
    std::size_t begin = 0;
    while (begin < line.size() && isspace(static_cast<unsigned char>(line[begin]))) {
        ++begin;
    }
    std::size_t end = line.size();
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        --end;
    }
    if (begin == end || line[begin] == '#') {
        blank = true;
        return Status::Ok;
    }
    istringstream input(line.substr(begin, end - begin));
    vector<string> parts;
    string token;
    while (input >> token) {
        parts.push_back(token);
        if (parts.size() > 9) return Status::Syntax;
    }
    command.clear();
    for (char ch : parts[0]) {
        if (!ascii_letter(ch)) return Status::Syntax;
        command.push_back(static_cast<char>(toupper(ch)));
    }
    for (std::size_t i = 1; i < parts.size(); ++i) {
        std::size_t at = parts[i].find('=');
        if (at == string::npos || at == 0 || at + 1 == parts[i].size()) {
            return Status::Syntax;
        }
        string key = parts[i].substr(0, at);
        for (char ch : key) {
            if (!ascii_letter(ch)) return Status::Syntax;
        }
        for (char &ch : key) ch = static_cast<char>(tolower(ch));
        string value = parts[i].substr(at + 1);
        if (fields.count(key) != 0) return Status::Duplicate;
        fields[key] = value;
    }
    return Status::Ok;
}

Status lex_parse_int(const string &value, i64 low, i64 high, i64 &result) {
    if (value.empty()) return Status::BadArg;
    std::size_t pos = (value[0] == '+' || value[0] == '-') ? 1 : 0;
    if (pos == value.size()) return Status::BadArg;
    for (std::size_t i = pos; i < value.size(); ++i) {
        if (!ascii_digit(value[i])) return Status::BadArg;
    }
    try {
        result = stoll(value);
    } catch (const exception &) {
        return Status::BadArg;
    }
    if (result < low || result > high) return Status::BadArg;
    return Status::Ok;
}

Status lex_parse_id(const string &value, string &result, std::size_t limit) {
    if (value.empty() || value.size() > limit) return Status::BadArg;
    for (char ch : value) {
        if (!id_char(ch)) return Status::BadArg;
    }
    result = value;
    for (char &ch : result) ch = static_cast<char>(tolower(ch));
    return Status::Ok;
}

Status lex_require_keys(const Fields &fields,
                        initializer_list<const char *> expected) {
    if (fields.size() != expected.size()) return Status::BadArg;
    for (const char *key : expected) {
        if (fields.count(key) == 0) return Status::BadArg;
    }
    return Status::Ok;
}

}  // namespace engine
