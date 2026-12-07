#include "app.hpp"

using namespace std;

namespace cse {

namespace {

bool list_has(const vector<string> &values, const string &value) {
    for (const string &item : values) {
        if (item == value) {
            return true;
        }
    }
    return false;
}

const vector<string> LANGS = {"py", "js", "cpp", "c"};
const vector<string> KINDS = {"core", "util", "test"};
const vector<string> FIELDS = {"lang", "kind", "loc", "blank", "comment", "cplx"};
const vector<string> METRICS = {"loc", "code", "blank", "comment", "cplx", "density", "risk"};

}  // namespace

bool token_ok(const string &value, int max_len) {
    if (value.empty() || static_cast<int>(value.size()) > max_len) {
        return false;
    }
    for (size_t i = 0; i < value.size(); i += 1) {
        char ch = value[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

string read_int(const string &token, int low, int high, int &out) {
    if (token.empty()) {
        return "ARGS";
    }
    size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return "ARGS";
    }
    int value = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return "ARGS";
        }
        value = value * 10 + (token[i] - '0');
        if (value > 100000000) {
            return "ARGS";
        }
    }
    if (start == 1) {
        value = -value;
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    out = value;
    return "";
}

string parse_add(const vector<string> &parts, AddArgs &out) {
    if (parts.size() != 8) {
        return "ARGS";
    }
    if (!token_ok(parts[1])) {
        return "ID";
    }
    if (!list_has(LANGS, parts[2]) || !list_has(KINDS, parts[3])) {
        return "ENUM";
    }
    string err = read_int(parts[4], 1, 20000, out.loc);
    if (!err.empty()) {
        return err;
    }
    err = read_int(parts[5], 0, 20000, out.blank);
    if (!err.empty()) {
        return err;
    }
    err = read_int(parts[6], 0, 20000, out.comment);
    if (!err.empty()) {
        return err;
    }
    err = read_int(parts[7], 0, 5000, out.cplx);
    if (!err.empty()) {
        return err;
    }
    out.id = parts[1];
    out.lang = parts[2];
    out.kind = parts[3];
    return "";
}

string parse_set(const vector<string> &parts, SetArgs &out) {
    if (parts.size() != 4) {
        return "ARGS";
    }
    if (!token_ok(parts[1])) {
        return "ID";
    }
    if (!list_has(FIELDS, parts[2])) {
        return "FIELD";
    }
    out.id = parts[1];
    out.field = parts[2];
    out.numeric = false;
    out.number = 0;
    out.text = parts[3];
    if (parts[2] == "lang") {
        if (!list_has(LANGS, parts[3])) {
            return "ENUM";
        }
    } else if (parts[2] == "kind") {
        if (!list_has(KINDS, parts[3])) {
            return "ENUM";
        }
    } else {
        int low = 0;
        int high = 20000;
        if (parts[2] == "loc") {
            low = 1;
        } else if (parts[2] == "cplx") {
            high = 5000;
        }
        string err = read_int(parts[3], low, high, out.number);
        if (!err.empty()) {
            return err;
        }
        out.numeric = true;
    }
    return "";
}

string parse_filter(const vector<string> &parts, FilterArgs &out, bool allow_empty) {
    size_t low = allow_empty ? 1 : 2;
    if (parts.size() < low || parts.size() > 3) {
        return "ARGS";
    }
    out.lang = parts.size() >= 2 ? parts[1] : "*";
    out.kind = parts.size() >= 3 ? parts[2] : "*";
    if (out.lang != "*" && !list_has(LANGS, out.lang)) {
        return "ENUM";
    }
    if (out.kind != "*" && !list_has(KINDS, out.kind)) {
        return "ENUM";
    }
    return "";
}

string parse_rank(const vector<string> &parts, RankArgs &out) {
    if (parts.size() != 3) {
        return "ARGS";
    }
    string err = read_int(parts[1], 1, 50, out.k);
    if (!err.empty()) {
        return err;
    }
    if (!list_has(METRICS, parts[2])) {
        return "ENUM";
    }
    out.metric = parts[2];
    return "";
}

string parse_count(const vector<string> &parts, int &out) {
    if (parts.empty() || parts.size() > 2) {
        return "ARGS";
    }
    if (parts.size() == 1) {
        out = 1;
        return "";
    }
    return read_int(parts[1], 1, 100, out);
}

string parse_batch(const vector<string> &parts, string &action) {
    if (parts.size() != 2) {
        return "ARGS";
    }
    if (parts[1] != "BEGIN" && parts[1] != "COMMIT" && parts[1] != "ROLLBACK") {
        return "ARGS";
    }
    action = parts[1];
    return "";
}

}  // namespace cse
