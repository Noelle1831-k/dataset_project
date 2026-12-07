#include "app.hpp"

using namespace std;

static bool parse_integer(const string &text, ll &value) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        pos++;
    }
    if (pos == text.size()) {
        return false;
    }
    ll parsed = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (parsed > 1000000000000LL) {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        pos++;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool parse_long(const string &text, ll &value) {
    return parse_integer(text, value);
}

bool parse_id(const string &text, int &value) {
    ll parsed = 0;
    if (!parse_integer(text, parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > 1000000000LL) {
        return false;
    }
    value = (int)parsed;
    return true;
}

bool parse_size(const string &text, ll &value) {
    ll parsed = 0;
    if (!parse_integer(text, parsed)) {
        return false;
    }
    if (parsed < 0 || parsed > 1000000000LL) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_record(const vector<string> &args, FileItem &record) {
    if (args.size() != 5) {
        return false;
    }
    int id = 0;
    ll size = 0;
    if (!parse_id(args[0], id) || !parse_size(args[2], size)) {
        return false;
    }
    if (args[1].empty() || args[3].empty() || args[4].empty()) {
        return false;
    }
    record.id = id;
    record.name = args[1];
    record.size = size;
    record.hash = args[3];
    record.dir = args[4];
    return true;
}

bool valid_kind(const string &kind) {
    return kind == "content" || kind == "name" || kind == "size";
}
