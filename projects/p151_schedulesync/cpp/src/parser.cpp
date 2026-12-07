#include "app.hpp"

#include <charconv>
#include <cctype>
#include <string>
#include <vector>

using namespace std;

bool tokenizeLine(const string &line, vector<string> &tokens) {
    tokens.clear();
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t begin = pos;
        while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        tokens.push_back(line.substr(begin, pos - begin));
    }
    return !tokens.empty();
}

bool parseLong(const string &text, long long low, long long high,
               long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '+' ? 1 : 0;
    if (start >= text.size()) {
        return false;
    }
    long long parsed = 0;
    const char *first = text.data() + start;
    const char *last = text.data() + text.size();
    auto result = from_chars(first, last, parsed);
    if (result.ec != errc() || result.ptr != last) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool validWord(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (!isalnum(code) && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

bool parseAdd(const vector<string> &args, AddValues &out) {
    if (args.size() != 5 && args.size() != 6) {
        return false;
    }
    long long ident = 0;
    long long priority = 0;
    long long start = 0;
    long long duration = 0;
    if (!parseLong(args[0], 1, 1000000000LL, ident)) {
        return false;
    }
    if (!parseLong(args[2], 1, 5, priority)) {
        return false;
    }
    if (!parseLong(args[3], 0, 10000, start)) {
        return false;
    }
    if (!parseLong(args[4], 1, 1440, duration)) {
        return false;
    }
    string tag = args.size() == 6 ? args[5] : "general";
    if (!validWord(args[1]) || !validWord(tag)) {
        return false;
    }
    out.ident = ident;
    out.title = args[1];
    out.priority = static_cast<int>(priority);
    out.start = static_cast<int>(start);
    out.duration = static_cast<int>(duration);
    out.tag = tag;
    return true;
}

bool parseUpdate(const vector<string> &args, UpdateValues &out) {
    if (args.size() != 4) {
        return false;
    }
    long long ident = 0;
    long long priority = 0;
    long long start = 0;
    long long duration = 0;
    if (!parseLong(args[0], 1, 1000000000LL, ident)) {
        return false;
    }
    if (!parseLong(args[1], 1, 5, priority)) {
        return false;
    }
    if (!parseLong(args[2], 0, 10000, start)) {
        return false;
    }
    if (!parseLong(args[3], 1, 1440, duration)) {
        return false;
    }
    out.ident = ident;
    out.priority = static_cast<int>(priority);
    out.start = static_cast<int>(start);
    out.duration = static_cast<int>(duration);
    return true;
}

bool parseWindow(const vector<string> &args, long long &begin, long long &end) {
    if (args.size() != 2) {
        return false;
    }
    if (!parseLong(args[0], 0, 1000000000LL, begin)) {
        return false;
    }
    if (!parseLong(args[1], 0, 1000000000LL, end)) {
        return false;
    }
    return begin <= end;
}
