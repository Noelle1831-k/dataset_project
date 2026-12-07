#include "app.hpp"

using namespace std;

static const long long TOKEN_INT_LIMIT = 1000000000000LL;

bool validToken(const string &text)
{
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parseInteger(const string &text, long long &value)
{
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long parsed = 0;
    for (size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > TOKEN_INT_LIMIT) {
            return false;
        }
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool parseBounded(const string &text, long long low, long long high,
                  long long &value, string &error)
{
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        error = "ARG";
        return false;
    }
    if (parsed < low || parsed > high) {
        error = "RANGE";
        return false;
    }
    value = parsed;
    error = "";
    return true;
}

string upperText(const string &text)
{
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

int modeCode(const string &text)
{
    string key = upperText(text);
    if (key == "WALK") {
        return 0;
    }
    if (key == "BIKE") {
        return 15;
    }
    if (key == "BUS") {
        return 40;
    }
    if (key == "CAR") {
        return 80;
    }
    return -1;
}

bool modeOk(const string &text)
{
    return text == "*" || modeCode(text) >= 0;
}

string fieldName(const string &text)
{
    string key = upperText(text);
    const string fields[] = {"MODE", "ORIGIN", "DEST", "DIST", "MINUTES", "COST", "TRAFFIC"};
    for (const string &field : fields) {
        if (key == field) {
            return key;
        }
    }
    return "";
}

bool parseRouteArgs(const vector<string> &args, Route &route, string &error)
{
    if (args.size() != 8) {
        error = "SYNTAX";
        return false;
    }
    if (!validToken(args[0]) || !validToken(args[2]) || !validToken(args[3])) {
        error = "ARG";
        return false;
    }
    if (modeCode(args[1]) < 0) {
        error = "MODE";
        return false;
    }
    long long dist = 0;
    long long minutes = 0;
    long long cost = 0;
    long long traffic = 0;
    if (!parseBounded(args[4], 1, 1000000, dist, error)) {
        return false;
    }
    if (!parseBounded(args[5], 1, 10000, minutes, error)) {
        return false;
    }
    if (!parseBounded(args[6], 0, 1000000, cost, error)) {
        return false;
    }
    if (!parseBounded(args[7], 0, 100, traffic, error)) {
        return false;
    }
    route.id = args[0];
    route.mode = upperText(args[1]);
    route.origin = args[2];
    route.dest = args[3];
    route.dist = dist;
    route.minutes = minutes;
    route.cost = cost;
    route.traffic = traffic;
    return true;
}
