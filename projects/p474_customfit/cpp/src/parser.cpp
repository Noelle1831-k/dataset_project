#include "app.hpp"

#include <sstream>

using namespace std;

namespace parser {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool valid_id(const string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
    for (size_t index = 0; index < token.size(); index += 1) {
        if (chars.find(token[index]) == string::npos) {
            return false;
        }
    }
    return true;
}

bool valid_name(const string &token) {
    if (token.size() < 1 || token.size() > 24) {
        return false;
    }
    const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
    for (size_t index = 0; index < token.size(); index += 1) {
        if (chars.find(token[index]) == string::npos) {
            return false;
        }
    }
    return true;
}

int parse_int(const string &token, bool &ok) {
    ok = false;
    if (token.empty()) {
        return 0;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
        if (index == token.size()) {
            return 0;
        }
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000LL) {
            return 0;
        }
        index += 1;
    }
    ok = true;
    return static_cast<int>(sign * value);
}

int in_range(const string &token, int low, int high, bool &ok) {
    int value = parse_int(token, ok);
    if (!ok || value < low || value > high) {
        ok = false;
        return 0;
    }
    return value;
}

bool parse_profile(const vector<string> &args, Profile &out, string &error) {
    if (args.size() != 4) {
        error = "ARG_COUNT";
        return false;
    }
    if (!valid_id(args[0])) {
        error = "INVALID_ID";
        return false;
    }
    bool ok = false;
    int level = in_range(args[1], 1, 10, ok);
    if (!ok) {
        error = "INVALID_LEVEL";
        return false;
    }
    if (args[2] != "strength" && args[2] != "cardio" && args[2] != "mobility" && args[2] != "loss") {
        error = "INVALID_GOAL";
        return false;
    }
    int minutes = in_range(args[3], 15, 180, ok);
    if (!ok) {
        error = "INVALID_MINUTES";
        return false;
    }
    out.uid = args[0];
    out.level = level;
    out.goal = args[2];
    out.minutes = minutes;
    return true;
}

bool parse_add(const vector<string> &args, Exercise &out, string &error) {
    if (args.size() != 5) {
        error = "ARG_COUNT";
        return false;
    }
    if (!valid_id(args[0])) {
        error = "INVALID_ID";
        return false;
    }
    if (!valid_name(args[1])) {
        error = "INVALID_NAME";
        return false;
    }
    if (args[2] != "strength" && args[2] != "cardio" && args[2] != "mobility") {
        error = "INVALID_CATEGORY";
        return false;
    }
    bool ok = false;
    int intensity = in_range(args[3], 1, 10, ok);
    if (!ok) {
        error = "INVALID_INTENSITY";
        return false;
    }
    int duration = in_range(args[4], 5, 120, ok);
    if (!ok) {
        error = "INVALID_DURATION";
        return false;
    }
    out.eid = args[0];
    out.name = args[1];
    out.category = args[2];
    out.intensity = intensity;
    out.duration = duration;
    return true;
}

bool parse_log(const vector<string> &args, Log &out, string &error) {
    if (args.size() != 4) {
        error = "ARG_COUNT";
        return false;
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        error = "INVALID_ID";
        return false;
    }
    bool ok = false;
    int day = in_range(args[2], 1, 366, ok);
    if (!ok) {
        error = "INVALID_DAY";
        return false;
    }
    int minutes = in_range(args[3], 1, 240, ok);
    if (!ok) {
        error = "INVALID_MINUTES";
        return false;
    }
    out.uid = args[0];
    out.eid = args[1];
    out.day = day;
    out.minutes = minutes;
    return true;
}

bool parse_list(const vector<string> &args, ListQuery &out, string &error) {
    if (args.size() != 2) {
        error = "ARG_COUNT";
        return false;
    }
    if (!valid_id(args[0])) {
        error = "INVALID_ID";
        return false;
    }
    if (args[1] != "all" && args[1] != "strength" && args[1] != "cardio" && args[1] != "mobility") {
        error = "INVALID_CATEGORY";
        return false;
    }
    out.uid = args[0];
    out.category = args[1];
    return true;
}

}
