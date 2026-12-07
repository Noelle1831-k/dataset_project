#include "app.hpp"

#include <cctype>
#include <climits>
#include <sstream>

using namespace std;

CommandError::CommandError(const string &value) : code(value) {}

namespace parser {

vector<string> tokens(const string &line) {
    istringstream stream(line);
    vector<string> items;
    string word;
    while (stream >> word) {
        items.push_back(word);
    }
    return items;
}

void require_count(const vector<string> &items, int expected) {
    if (static_cast<int>(items.size()) != expected) {
        throw CommandError("ERR SYNTAX");
    }
}

int parse_int(const string &text, int low, int high) {
    if (text.empty()) {
        throw CommandError("ERR ARG");
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index == text.size()) {
        throw CommandError("ERR ARG");
    }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw CommandError("ERR ARG");
        }
        value = value * 10 + (ch - '0');
        if (value > 900000000000000000LL) {
            throw CommandError("ERR ARG");
        }
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        throw CommandError("ERR ARG");
    }
    return static_cast<int>(value);
}

Event parse_event_args(const vector<string> &items) {
    require_count(items, 5);
    Event event;
    event.ident = parse_int(items[1], 1, MAX_ID);
    event.start = parse_int(items[2], 0, MAX_TIME);
    event.end = parse_int(items[3], 0, MAX_TIME);
    event.score = parse_int(items[4], 0, MAX_SCORE);
    if (event.start >= event.end) {
        throw CommandError("ERR ARG");
    }
    return event;
}

}
