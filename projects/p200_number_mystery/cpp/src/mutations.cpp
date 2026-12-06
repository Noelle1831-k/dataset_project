#include "app.hpp"

using namespace std;

static vector<string> gen_rules() {
    static const char *items[] = {"LIN", "ALT", "GEO", "FIB"};
    return rule_names(items, 4);
}

static vector<string> op_rules() {
    static const char *items[] = {"SUM", "PRODX", "MAXGAP", "CNTEVEN"};
    return rule_names(items, 4);
}

vector<string> create_level(Store &store, const vector<string> &toks) {
    if (toks.size() != 7) {
        return vector<string>{"ERR SYNTAX"};
    }
    string lid;
    string gen;
    string op;
    long long a = 0;
    long long b = 0;
    long long n = 0;
    bool ok_id = parse_identifier(toks[1], lid);
    bool ok_gen = parse_rule(toks[2], gen_rules(), gen);
    bool ok_op = parse_rule(toks[3], op_rules(), op);
    bool ok_a = parse_integer(toks[4], a);
    bool ok_b = parse_integer(toks[5], b);
    bool ok_n = parse_integer(toks[6], n);
    if (!ok_id || !ok_a || !ok_b || !ok_n) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!ok_gen || !ok_op) {
        return vector<string>{"ERR BAD_RULE"};
    }
    if (a < 0 || a > 1000 || b < 0 || b > 1000 || n < 1 || n > MAX_PUZZLE_LEN) {
        return vector<string>{"ERR RANGE"};
    }
    if (store_has(store, lid)) {
        return vector<string>{"ERR DUP_ID"};
    }
    if (store_count(store) >= MAX_LEVELS) {
        return vector<string>{"ERR LIMIT"};
    }
    Level level = make_level(lid, gen, op, (int)a, (int)b, (int)n);
    store_add(store, level);
    history_push(store, "LEVEL", lid, NULL);
    return vector<string>{"LEVEL " + lid + " ready"};
}

vector<string> answer_level(Store &store, const vector<string> &toks) {
    if (toks.size() != 3) {
        return vector<string>{"ERR SYNTAX"};
    }
    string lid;
    long long value = 0;
    if (!parse_identifier(toks[1], lid) || !parse_integer(toks[2], value)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (value < 0) {
        return vector<string>{"ERR BAD_VALUE"};
    }
    Level *level = store_get(store, lid);
    if (level == NULL) {
        return vector<string>{"ERR NO_LEVEL"};
    }
    if (level->solved) {
        return vector<string>{"ERR SOLVED"};
    }
    Snapshot snap = snapshot_of(*level);
    if (value == level->answer) {
        long long points = 100 + 10 * (long long)level->n - 25 * (long long)level->hints -
                           8 * (long long)level->attempts;
        if (points < 1) {
            points = 1;
        }
        level->solved = true;
        level->score = points;
        history_push(store, "ANSWER", lid, &snap);
        long long total = store_score_sum(store);
        return vector<string>{"CORRECT " + lid + " " + to_string(points) +
                              " answer=" + to_string(level->answer) +
                              " total=" + to_string(total)};
    }
    level->attempts += 1;
    history_push(store, "ANSWER", lid, &snap);
    return vector<string>{"WRONG " + lid + " " + to_string(level->attempts)};
}

vector<string> request_hint(Store &store, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    string lid;
    if (!parse_identifier(toks[1], lid)) {
        return vector<string>{"ERR SYNTAX"};
    }
    Level *level = store_get(store, lid);
    if (level == NULL) {
        return vector<string>{"ERR NO_LEVEL"};
    }
    if (level->solved) {
        return vector<string>{"ERR SOLVED"};
    }
    if (level->hints >= MAX_HINTS) {
        return vector<string>{"ERR HINT_LIMIT"};
    }
    Snapshot snap = snapshot_of(*level);
    level->hints += 1;
    history_push(store, "HINT", lid, &snap);
    string body;
    if (level->hints == 1) {
        body = "GEN=" + level->gen + " OP=" + level->op + " N=" + to_string(level->n);
    } else if (level->hints == 2) {
        string parity = (level->answer % 2 == 0) ? "EVEN" : "ODD";
        body = "PARITY=" + parity + " DIGITS=" + to_string(to_string(level->answer).size());
    } else {
        body = "MOD100=" + to_string(level->answer % 100);
    }
    return vector<string>{"HINT " + lid + " " + to_string(level->hints) + " " + body};
}
