#include "app.hpp"

#include <sstream>

using namespace std;

static string upper_word(const string &text)
{
    string value = text;
    for (size_t i = 0; i < value.size(); i += 1) {
        if (value[i] >= 'a' && value[i] <= 'z') {
            value[i] = static_cast<char>(value[i] - 'a' + 'A');
        }
    }
    return value;
}

vector<string> split_line(const string &line)
{
    vector<string> parts;
    string token;
    stringstream stream(line);
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool parse_int(const string &text, int low, int high, int &value)
{
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    long long number = 0;
    try {
        number = stoll(text, &pos);
    } catch (...) {
        return false;
    }
    if (pos != text.size()) {
        return false;
    }
    if (number < low || number > high) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool parse_id(const string &text, string &value)
{
    if (text.empty() || text.size() > 8) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    value = text;
    return true;
}

bool parse_dir(const string &text, int &dr, int &dc)
{
    string key = upper_word(text);
    if (key == "U") {
        dr = -1;
        dc = 0;
        return true;
    }
    if (key == "D") {
        dr = 1;
        dc = 0;
        return true;
    }
    if (key == "L") {
        dr = 0;
        dc = -1;
        return true;
    }
    if (key == "R") {
        dr = 0;
        dc = 1;
        return true;
    }
    return false;
}

static bool route_block(const vector<string> &parts, Parsed &out)
{
    if (parts.size() < 3) {
        return false;
    }
    string action = upper_word(parts[1]);
    if (action == "ADD" && parts.size() == 7) {
        string bid;
        int values[4];
        if (!parse_id(parts[2], bid)) {
            return false;
        }
        for (int i = 0; i < 4; i += 1) {
            if (!parse_int(parts[3 + i], 0, 64, values[i])) {
                return false;
            }
        }
        out.command = "BLOCK";
        out.args.push_back("ADD");
        out.args.push_back(bid);
        for (int i = 0; i < 4; i += 1) {
            out.args.push_back(to_string(values[i]));
        }
        return true;
    }
    if (action == "DEL" && parts.size() == 3) {
        string bid;
        if (parse_id(parts[2], bid)) {
            out.command = "BLOCK";
            out.args.push_back("DEL");
            out.args.push_back(bid);
            return true;
        }
        return false;
    }
    if (action == "MOVE" && parts.size() == 5) {
        string bid;
        int dr;
        int dc;
        int steps;
        if (!parse_id(parts[2], bid) || !parse_dir(parts[3], dr, dc)) {
            return false;
        }
        if (!parse_int(parts[4], 1, 9, steps)) {
            return false;
        }
        out.command = "BLOCK";
        out.args.push_back("MOVE");
        out.args.push_back(bid);
        out.args.push_back(upper_word(parts[3]));
        out.args.push_back(to_string(dr));
        out.args.push_back(to_string(dc));
        out.args.push_back(to_string(steps));
        return true;
    }
    return false;
}

static bool route_state(const vector<string> &parts, Parsed &out)
{
    out.command = "STATE";
    if (parts.size() == 1) {
        out.args.push_back("ALL");
        return true;
    }
    if (parts.size() == 3 && upper_word(parts[1]) == "BLOCK") {
        string bid;
        if (parse_id(parts[2], bid)) {
            out.args.push_back("BLOCK");
            out.args.push_back(bid);
            return true;
        }
        return false;
    }
    if (parts.size() == 4 && upper_word(parts[1]) == "CELL") {
        int r;
        int c;
        if (!parse_int(parts[2], 0, 64, r) || !parse_int(parts[3], 0, 64, c)) {
            return false;
        }
        out.args.push_back("CELL");
        out.args.push_back(to_string(r));
        out.args.push_back(to_string(c));
        return true;
    }
    return false;
}

bool route_line(const vector<string> &parts, Parsed &out)
{
    out.command.clear();
    out.args.clear();
    if (parts.empty()) {
        return false;
    }
    string name = upper_word(parts[0]);
    if (name == "QUIT" && parts.size() == 1) {
        out.command = "QUIT";
        return true;
    }
    if (name == "INIT" && parts.size() == 2) {
        int level;
        if (parse_int(parts[1], 1, 3, level)) {
            out.command = "INIT";
            out.args.push_back(to_string(level));
            return true;
        }
        return false;
    }
    if (name == "BLOCK") {
        return route_block(parts, out);
    }
    if (name == "MOVE" && parts.size() == 2) {
        int dr;
        int dc;
        if (parse_dir(parts[1], dr, dc)) {
            out.command = "MOVE";
            out.args.push_back(upper_word(parts[1]));
            out.args.push_back(to_string(dr));
            out.args.push_back(to_string(dc));
            return true;
        }
        return false;
    }
    if (name == "UNDO" && parts.size() == 2) {
        int count;
        if (parse_int(parts[1], 1, 999, count)) {
            out.command = "UNDO";
            out.args.push_back(to_string(count));
            return true;
        }
        return false;
    }
    if (name == "STATE") {
        return route_state(parts, out);
    }
    if (name == "STATS" && parts.size() == 1) {
        out.command = "STATS";
        return true;
    }
    if (name == "RANK") {
        int top = 5;
        if (parts.size() == 2 && !parse_int(parts[1], 1, 50, top)) {
            return false;
        }
        if (parts.size() > 2) {
            return false;
        }
        out.command = "RANK";
        out.args.push_back(to_string(top));
        return true;
    }
    return false;
}
