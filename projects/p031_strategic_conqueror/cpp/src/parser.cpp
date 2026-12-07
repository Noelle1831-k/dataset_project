#include "app.hpp"

const int TERRAIN_N = 5;
const char *TERRAIN_NAMES[TERRAIN_N] = {"PLAIN", "HILL", "FOREST", "MOUNTAIN", "FORT"};
const int TERRAIN_MULS[TERRAIN_N] = {100, 130, 115, 160, 200};
const int TERRAIN_COSTS[TERRAIN_N] = {1, 3, 2, 5, 2};
const int UNIT_N = 3;
const char *UNIT_NAMES[UNIT_N] = {"INFANTRY", "CAVALRY", "ARCHER"};
const int UNIT_MULS[UNIT_N] = {100, 125, 110};

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur = "";
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (cur.size() > 0) {
                out.push_back(cur);
                cur = "";
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (cur.size() > 0) {
        out.push_back(cur);
    }
    return out;
}

string to_upper(const string &s) {
    string out = s;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = (char)(out[i] - 32);
        }
    }
    return out;
}

ParseInt parse_integer(const string &tok) {
    ParseInt res;
    res.ok = false;
    res.value = 0;
    if (tok.size() == 0) {
        return res;
    }
    bool neg = false;
    size_t i = 0;
    if (tok[0] == '-') {
        neg = true;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (i >= tok.size()) {
        return res;
    }
    int total = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return res;
        }
        total = total * 10 + (ch - '0');
        i += 1;
    }
    if (neg) {
        total = -total;
    }
    res.ok = true;
    res.value = total;
    return res;
}

ParseInt parse_nonneg(const string &tok) {
    ParseInt res = parse_integer(tok);
    if (!res.ok || res.value < 0) {
        res.ok = false;
        res.value = 0;
    }
    return res;
}

int terrain_mul(const string &name) {
    for (int i = 0; i < TERRAIN_N; i += 1) {
        if (name == TERRAIN_NAMES[i]) {
            return TERRAIN_MULS[i];
        }
    }
    return -1;
}

int terrain_cost(const string &name) {
    for (int i = 0; i < TERRAIN_N; i += 1) {
        if (name == TERRAIN_NAMES[i]) {
            return TERRAIN_COSTS[i];
        }
    }
    return -1;
}

int unit_mul(const string &name) {
    for (int i = 0; i < UNIT_N; i += 1) {
        if (name == UNIT_NAMES[i]) {
            return UNIT_MULS[i];
        }
    }
    return -1;
}

bool is_terrain(const string &name) {
    return terrain_mul(name) >= 0;
}

bool is_unit(const string &name) {
    return unit_mul(name) >= 0;
}
