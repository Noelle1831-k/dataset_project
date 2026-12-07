#include "app.hpp"

#include <cctype>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+') {
        return false;
    }
    if (token[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long value = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char digit = token[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        value = value * 10 + (digit - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    out = static_cast<int>(value);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool normalize_title(const vector<string> &parts, string &out) {
    string title = "";
    for (size_t index = 0; index < parts.size(); index += 1) {
        if (index > 0) {
            title += " ";
        }
        title += parts[index];
    }
    if (title.empty() || title.size() > 80) {
        return false;
    }
    for (size_t index = 0; index < title.size(); index += 1) {
        int code = static_cast<int>(title[index]);
        if (code < 32 || code > 126) {
            return false;
        }
    }
    out = title;
    return true;
}

bool parse_add(const vector<string> &args, Task &out) {
    if (args.size() < 5) {
        return false;
    }
    int id = 0;
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    if (!parse_int(args[0], id) || !parse_int(args[1], priority)) {
        return false;
    }
    if (!parse_int(args[2], duration) || !parse_int(args[3], deadline)) {
        return false;
    }
    if (!in_range(id, 1, 999999) || !in_range(priority, 1, 5)) {
        return false;
    }
    if (!in_range(duration, 1, 1440) || !in_range(deadline, 0, 20000)) {
        return false;
    }
    vector<string> parts(args.begin() + 4, args.end());
    string title;
    if (!normalize_title(parts, title)) {
        return false;
    }
    out.id = id;
    out.priority = priority;
    out.duration = duration;
    out.deadline = deadline;
    out.done = false;
    out.title = title;
    return true;
}

bool parse_update(const vector<string> &args, int &id, int &priority, int &duration, int &deadline) {
    if (args.size() != 4) {
        return false;
    }
    if (!parse_int(args[0], id) || !parse_int(args[1], priority)) {
        return false;
    }
    if (!parse_int(args[2], duration) || !parse_int(args[3], deadline)) {
        return false;
    }
    if (!in_range(id, 1, 999999) || !in_range(priority, 1, 5)) {
        return false;
    }
    if (!in_range(duration, 1, 1440) || !in_range(deadline, 0, 20000)) {
        return false;
    }
    return true;
}

bool parse_id_arg(const vector<string> &args, int &out) {
    if (args.size() != 1) {
        return false;
    }
    int id = 0;
    if (!parse_int(args[0], id)) {
        return false;
    }
    if (!in_range(id, 1, 999999)) {
        return false;
    }
    out = id;
    return true;
}

string parse_status(const string &token) {
    string upper = "";
    for (size_t index = 0; index < token.size(); index += 1) {
        upper += static_cast<char>(toupper(static_cast<unsigned char>(token[index])));
    }
    if (upper == "TODO" || upper == "DONE" || upper == "ALL") {
        return upper;
    }
    return "";
}
