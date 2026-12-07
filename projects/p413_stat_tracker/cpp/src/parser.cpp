#include "app.hpp"

using namespace std;

static bool is_known_command(const string &command) {
    static const char *names[] = {
        "INIT", "ADD", "UPDATE", "DEL", "UNDO", "QUERY", "RANK", "STATS", "QUIT"
    };
    for (size_t index = 0; index < sizeof(names) / sizeof(names[0]); ++index) {
        if (command == names[index]) {
            return true;
        }
    }
    return false;
}

long long parse_int(const string &token, long long low, long long high) {
    if (token.empty()) {
        throw InputError("ERR ARG");
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        throw InputError("ERR ARG");
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw InputError("ERR ARG");
        }
    }
    long long value = 0;
    try {
        value = stoll(token);
    } catch (const exception &) {
        throw InputError("ERR ARG");
    }
    if (value < low || value > high) {
        throw InputError("ERR ARG");
    }
    return value;
}

bool valid_name(const string &token) {
    if (token.empty() || static_cast<int>(token.size()) > kMaxName) {
        return false;
    }
    for (size_t index = 0; index < token.size(); ++index) {
        unsigned char code = static_cast<unsigned char>(token[index]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

string parse_metric(const string &token) {
    string metric = token;
    transform(metric.begin(), metric.end(), metric.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (metric == "goals" || metric == "assists" ||
            metric == "saves" || metric == "points") {
        return metric;
    }
    throw InputError("ERR METRIC");
}

bool parse_line(const string &line, ParsedLine &out) {
    size_t begin = 0;
    while (begin < line.size() && isspace(static_cast<unsigned char>(line[begin]))) {
        ++begin;
    }
    size_t end = line.size();
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        --end;
    }
    if (begin == end) {
        return false;
    }
    string trimmed = line.substr(begin, end - begin);
    istringstream stream(trimmed);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    out.command = parts[0];
    transform(out.command.begin(), out.command.end(), out.command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (!is_known_command(out.command)) {
        throw InputError("ERR SYNTAX");
    }
    out.args.assign(parts.begin() + 1, parts.end());
    return true;
}
