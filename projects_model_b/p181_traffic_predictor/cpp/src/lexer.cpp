#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool token_char(char ch) {
    unsigned char value = static_cast<unsigned char>(ch);
    return std::isalnum(value) != 0 || ch == '_' || ch == '-';
}

}  // namespace

LexedLine engine::lex_line(const string& line) {
    LexedLine result;
    size_t begin = 0;
    while (begin < line.size() &&
           std::isspace(static_cast<unsigned char>(line[begin])) != 0) {
        begin += 1;
    }
    if (begin == line.size()) {
        return result;
    }
    size_t end = line.size();
    while (end > begin &&
           std::isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
        end -= 1;
    }
    size_t pos = begin;
    while (pos < end &&
           std::isspace(static_cast<unsigned char>(line[pos])) == 0) {
        pos += 1;
    }
    result.command = line.substr(begin, pos - begin);
    for (char& ch : result.command) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    while (pos < end) {
        while (pos < end &&
               std::isspace(static_cast<unsigned char>(line[pos])) != 0) {
            pos += 1;
        }
        if (pos >= end) {
            break;
        }
        size_t stop = pos;
        while (stop < end &&
               std::isspace(static_cast<unsigned char>(line[stop])) == 0) {
            stop += 1;
        }
        result.args.push_back(line.substr(pos, stop - pos));
        pos = stop;
    }
    result.present = true;
    return result;
}

bool engine::is_token(const string& text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        if (!token_char(ch)) {
            return false;
        }
    }
    return true;
}

IntResult engine::parse_int(const string& text) {
    IntResult result;
    if (text.empty() || text.size() > 12) {
        result.error = "BAD_INT";
        return result;
    }
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            result.error = "BAD_INT";
            return result;
        }
        value = value * 10 + (ch - '0');
    }
    result.ok = true;
    result.value = value;
    return result;
}

IntResult engine::parse_bounded(const string& text, i64 low, i64 high) {
    IntResult result = parse_int(text);
    if (!result.ok) {
        return result;
    }
    if (result.value < low || result.value > high) {
        result.ok = false;
        result.error = "BAD_RANGE";
    }
    return result;
}

string engine::parse_field(const string& text) {
    string field;
    for (char ch : text) {
        field.push_back(static_cast<char>(
            std::tolower(static_cast<unsigned char>(ch))));
    }
    if (field == "volume" || field == "capacity" ||
        field == "freeflow" || field == "status") {
        return field;
    }
    return "";
}

string engine::parse_status(const string& text) {
    string status;
    for (char ch : text) {
        status.push_back(static_cast<char>(
            std::toupper(static_cast<unsigned char>(ch))));
    }
    if (status == "OPEN" || status == "CLOSED") {
        return status;
    }
    return "";
}
