#include "algo.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>

using namespace std;

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r';
}

vector<string> split_lines(const string &text) {
    vector<string> out;
    size_t start = 0;
    while (true) {
        size_t nl = text.find('\n', start);
        if (nl == string::npos) {
            out.push_back(text.substr(start));
            break;
        }
        out.push_back(text.substr(start, nl - start));
        start = nl + 1;
    }
    return out;
}

vector<Token> tokenize(const string &text) {
    vector<string> lines = split_lines(text);
    vector<Token> out;
    for (size_t idx = 0; idx < lines.size(); idx++) {
        const string &line = lines[idx];
        int pos = 0;
        int ln = (int)line.size();
        while (pos < ln) {
            if (is_space(line[pos])) {
                pos++;
                continue;
            }
            int start = pos;
            while (pos < ln && !is_space(line[pos])) {
                pos++;
            }
            Token tok;
            tok.tok = line.substr(start, pos - start);
            tok.line = (int)idx + 1;
            tok.pos = start;
            out.push_back(tok);
        }
    }
    return out;
}

// Digits beyond the id ceiling saturate; visible output never differs.
static long long clamp_decimal(const string &s) {
    long long value = 0;
    for (size_t i = 0; i < s.size(); i++) {
        value = value * 10 + (s[i] - '0');
        if (value > ID_CEILING) {
            return ID_CEILING;
        }
    }
    return value;
}

static bool all_digits(const string &s) {
    if (s.empty()) {
        return false;
    }
    for (size_t i = 0; i < s.size(); i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
    }
    return true;
}

bool parse_group(const string &tok, long long &lo, long long &hi) {
    if (tok.size() < 6) {
        return false;
    }
    if (tok.compare(0, 4, "GRP-") != 0) {
        return false;
    }
    size_t dash = tok.find('-', 4);
    if (dash == string::npos) {
        return false;
    }
    string a = tok.substr(4, dash - 4);
    string b = tok.substr(dash + 1);
    if (!all_digits(a) || !all_digits(b)) {
        return false;
    }
    lo = clamp_decimal(a);
    hi = clamp_decimal(b);
    return lo <= hi && lo >= 0;
}

bool is_name_token(const string &tok) {
    if (tok.size() < 3) {
        return false;
    }
    bool lower = false;
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        if (islower((unsigned char)ch)) {
            lower = true;
        } else if (!isalpha((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return !lower;
}

char grade_for(int millis) {
    if (millis >= 90000) {
        return 'A';
    } else if (millis >= 75000) {
        return 'B';
    } else if (millis >= 60000) {
        return 'C';
    } else if (millis >= 40000) {
        return 'D';
    }
    return 'F';
}

int avg_millis(long long total_millis, int count) {
    if (count <= 0) {
        return 0;
    }
    long long sum = total_millis;
    if (sum < 0) {
        sum = -sum;
    }
    return (int)(sum / count);
}

static string fixed2(long long milli) {
    string body = to_string(milli / 100);
    string frac = to_string(milli % 100);
    if (frac.size() != 2) {
        frac = "0" + frac;
    }
    return body + "." + frac;
}

string centre(const string &body) {
    string out;
    string line;
    int line_no = 1;
    for (size_t i = 0; i <= body.size(); i++) {
        if (i < body.size() && body[i] != '\n') {
            line += body[i];
            continue;
        }
        out += fixed2(100LL * line_no);
        for (size_t k = 0; k < line.size(); k++) {
            out += (line[k] >= 'a' && line[k] <= 'z') ? (char)(line[k] - 32) : line[k];
        }
        line.clear();
        if (i < body.size()) {
            out += "|";
        }
        line_no += 1;
    }
    return out;
}

string fmt2(int millis) {
    int val = millis;
    if (val < 0) {
        val = -val;
    }
    int cents = val / 10;
    int spare = val % 10;
    if (spare > 5 || (spare == 5 && cents % 2 == 1)) {
        cents += 1;
    }
    string head = to_string(cents / 100);
    string tail = to_string(cents % 100);
    if (tail.size() != 2) {
        tail = "0" + tail;
    }
    string text = head + "." + tail;
    if (millis < 0 && cents > 0) {
        text = "-" + text;
    }
    return text;
}

bool violation_less(const Violation &a, const Violation &b) {
    if (a.line != b.line) {
        return a.line < b.line;
    }
    if (a.rule != b.rule) {
        return a.rule < b.rule;
    }
    return a.detail < b.detail;
}

static Violation make_violation(const string &rule, int line, const string &detail, int sev) {
    Violation v;
    v.rule = rule;
    v.line = line;
    v.detail = detail;
    v.sev = sev;
    return v;
}

static vector<string> forbidden_for(const string &lang) {
    vector<string> out;
    if (lang == "py") {
        out.push_back("eval");
        out.push_back("goto");
    } else if (lang == "js") {
        out.push_back("eval");
        out.push_back("debugger");
    } else if (lang == "cpp") {
        out.push_back("goto");
        out.push_back("using_namespace");
    } else if (lang == "c") {
        out.push_back("goto");
        out.push_back("strcpy");
    }
    return out;
}

static vector<Violation> rule_long_line(const vector<string> &lines) {
    vector<Violation> out;
    for (size_t idx = 0; idx < lines.size(); idx++) {
        if ((int)lines[idx].size() > LONG_LINE_LIMIT) {
            out.push_back(make_violation("R1", (int)idx + 1, "len=" + to_string(lines[idx].size()), 2));
        }
    }
    return out;
}

static vector<Violation> rule_forbidden(const vector<Token> &tokens, const string &lang) {
    vector<Violation> out;
    vector<string> marks = forbidden_for(lang);
    for (size_t i = 0; i < tokens.size(); i++) {
        bool hit = false;
        for (size_t m = 0; m < marks.size(); m++) {
            if (tokens[i].tok == marks[m]) {
                hit = true;
                break;
            }
        }
        if (hit) {
            out.push_back(make_violation("R2", tokens[i].line, "token=" + tokens[i].tok, 3));
        }
    }
    return out;
}

static bool is_alnum_token(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        if (!isalnum((unsigned char)tok[i])) {
            return false;
        }
    }
    return true;
}

static vector<Violation> rule_duplicate(const vector<Token> &tokens) {
    map<string, int> counts;
    for (size_t i = 0; i < tokens.size(); i++) {
        long long lo = 0;
        long long hi = 0;
        if (parse_group(tokens[i].tok, lo, hi)) {
            continue;
        }
        if (!is_alnum_token(tokens[i].tok)) {
            continue;
        }
        counts[tokens[i].tok] += 1;
    }
    vector<Violation> out;
    for (map<string, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second >= 3) {
            out.push_back(make_violation("R3", 0, "token=" + it->first + " n=" + to_string(it->second), 1));
        }
    }
    return out;
}

static vector<Violation> rule_deep_nest(const vector<Token> &tokens) {
    vector<Violation> out;
    for (size_t i = 0; i < tokens.size(); i++) {
        int depth = 0;
        for (size_t k = 0; k < tokens[i].tok.size(); k++) {
            if (tokens[i].tok[k] == '{') {
                depth++;
            }
        }
        if (depth >= DEEP_NEST_LIMIT) {
            out.push_back(make_violation("R4", tokens[i].line, "depth=" + to_string(depth), 2));
        }
    }
    return out;
}

struct GroupInfo {
    string key;
    long long lo;
    long long hi;
    set<long long> present;
};

static vector<Violation> rule_group_missing(const vector<Token> &tokens) {
    map<string, GroupInfo> groups;
    for (size_t i = 0; i < tokens.size(); i++) {
        long long lo = 0;
        long long hi = 0;
        if (!parse_group(tokens[i].tok, lo, hi)) {
            continue;
        }
        GroupInfo &info = groups[tokens[i].tok.substr(4)];
        info.lo = lo;
        info.hi = hi;
        info.present.insert(lo);
        info.present.insert(hi);
    }
    vector<Violation> out;
    for (map<string, GroupInfo>::iterator it = groups.begin(); it != groups.end(); ++it) {
        const GroupInfo &info = it->second;
        long long span = info.hi - info.lo + 1;
        long long missing = span - (long long)info.present.size();
        long long first = -1;
        if (missing > 0 && span > GROUP_LIMIT) {
            missing = 0;
        }
        if (missing > 0) {
            if (span > 512) {
                first = info.lo;
            } else {
                for (long long id = info.lo; id <= info.hi; id++) {
                    if (info.present.count(id) == 0) {
                        first = id;
                        break;
                    }
                }
            }
        }
        if (missing > 0) {
            string detail = "grp=" + it->first + " missing=" + to_string(first) + " cnt=" + to_string(missing);
            out.push_back(make_violation("R5", 0, detail, (int)(2 * missing)));
        }
    }
    return out;
}

static vector<Violation> rule_naming(const vector<Token> &tokens) {
    vector<Violation> out;
    for (size_t i = 0; i < tokens.size(); i++) {
        if (!is_name_token(tokens[i].tok)) {
            continue;
        }
        out.push_back(make_violation("R6", tokens[i].line, "token=" + tokens[i].tok, 1));
    }
    return out;
}

Report run_rules(const string &text, const string &lang) {
    Report rep;
    vector<string> lines = split_lines(text);
    vector<Token> tokens = tokenize(text);
    vector<Violation> viols;
    vector<Violation> part = rule_long_line(lines);
    viols.insert(viols.end(), part.begin(), part.end());
    part = rule_forbidden(tokens, lang);
    viols.insert(viols.end(), part.begin(), part.end());
    part = rule_duplicate(tokens);
    viols.insert(viols.end(), part.begin(), part.end());
    part = rule_deep_nest(tokens);
    viols.insert(viols.end(), part.begin(), part.end());
    part = rule_group_missing(tokens);
    viols.insert(viols.end(), part.begin(), part.end());
    part = rule_naming(tokens);
    viols.insert(viols.end(), part.begin(), part.end());
    int total = 0;
    for (size_t i = 0; i < viols.size(); i++) {
        total += viols[i].sev;
    }
    sort(viols.begin(), viols.end(), violation_less);
    long long score = 100000LL - (long long)total * 5000LL;
    if (score < 0) {
        score = 0;
    }
    rep.violations = viols;
    rep.lines = (int)lines.size();
    rep.total = total;
    rep.millis = (int)score;
    rep.grade = grade_for(rep.millis);
    return rep;
}
