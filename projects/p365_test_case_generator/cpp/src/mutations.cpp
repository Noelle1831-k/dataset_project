#include "app.hpp"

static bool read_weight(const std::vector<std::string> &tok, size_t idx, int &out) {
    int w = 0;
    if (!parse_int(tok[idx], w)) {
        return false;
    }
    if (w < 1 || w > MAX_WEIGHT) {
        return false;
    }
    out = w;
    return true;
}

static int floor_div2(int total) {
    int q = total / 2;
    int r = total % 2;
    if (total < 0 && r != 0) {
        q -= 1;
    }
    return q;
}

static int gen_point(const Suite &suite, int i, int j) {
    int mid = floor_div2(suite.lo + suite.hi);
    int up = floor_div2(suite.lo + suite.hi + 1);
    int spread = suite.hi - suite.lo;
    int step = spread / 7;
    if (step < 1) {
        step = 1;
    }
    int base[8] = {suite.lo, suite.hi, 0, mid, up, suite.lo + step, suite.hi - step, -step};
    int v = base[(i * 3 + j * 5 + spread) % 8];
    v += (i % 3) - 1;
    if (v < suite.lo) {
        v = suite.lo;
    }
    if (v > suite.hi) {
        v = suite.hi;
    }
    return v;
}

std::string op_suite(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() != 4) {
        return "ERR ARG";
    }
    if (!valid_name(tok[0])) {
        return "ERR ARG";
    }
    int arity = 0;
    if (!parse_int(tok[1], arity)) {
        return "ERR ARG";
    }
    if (arity < 1 || arity > MAX_ARITY) {
        return "ERR ARG";
    }
    int lo = 0;
    int hi = 0;
    if (!parse_range(tok[2], tok[3], lo, hi)) {
        return "ERR ARG";
    }
    if (store_find(store, tok[0]) != nullptr) {
        return "ERR DUP";
    }
    Suite suite;
    suite.name = tok[0];
    suite.arity = arity;
    suite.lo = lo;
    suite.hi = hi;
    suite.next_id = 1;
    if (!store_put(store, suite)) {
        return "ERR CAP";
    }
    return "OK SUITE " + tok[0] + " " + std::to_string(arity) + " " + std::to_string(lo) + " " + std::to_string(hi);
}

std::string op_add(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() < 3) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    int kind = parse_kind(tok[1]);
    if (kind < 0) {
        return "ERR KIND";
    }
    int weight = 0;
    if (!read_weight(tok, 2, weight)) {
        return "ERR WEIGHT";
    }
    std::vector<std::string> arg_toks(tok.begin() + 3, tok.end());
    std::vector<int> args;
    if (!parse_vector(arg_toks, suite->arity, args)) {
        return "ERR ARG";
    }
    if (static_cast<int>(suite->cases.size()) >= MAX_CASES) {
        return "ERR CAP";
    }
    Case c;
    c.cid = "C" + std::to_string(suite->next_id);
    c.kind = kind;
    c.weight = weight;
    c.args = args;
    c.expected = expect_of(args);
    suite->cases.push_back(c);
    suite->next_id += 1;
    return "OK ADD " + c.cid;
}

std::string op_upd(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() < 3) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    Case *c = suite_find(*suite, tok[1]);
    if (c == nullptr) {
        return "ERR ID";
    }
    int kind = parse_kind(tok[2]);
    if (kind < 0) {
        return "ERR KIND";
    }
    if (tok.size() < 4) {
        return "ERR ARG";
    }
    int weight = 0;
    if (!read_weight(tok, 3, weight)) {
        return "ERR WEIGHT";
    }
    std::vector<std::string> arg_toks(tok.begin() + 4, tok.end());
    std::vector<int> args;
    if (!parse_vector(arg_toks, suite->arity, args)) {
        return "ERR ARG";
    }
    c->kind = kind;
    c->weight = weight;
    c->args = args;
    c->expected = expect_of(args);
    return "OK UPD " + c->cid;
}

std::string op_del(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() != 2) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    int idx = -1;
    for (size_t i = 0; i < suite->cases.size(); i++) {
        if (suite->cases[i].cid == tok[1]) {
            idx = static_cast<int>(i);
            break;
        }
    }
    if (idx < 0) {
        return "ERR ID";
    }
    suite->cases.erase(suite->cases.begin() + idx);
    return "OK DEL " + tok[1];
}

std::string op_gen(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() != 3) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    int kind = parse_kind(tok[1]);
    if (kind < 0) {
        return "ERR KIND";
    }
    int count = 0;
    if (!parse_int(tok[2], count)) {
        return "ERR ARG";
    }
    if (count < 1 || count > MAX_GEN) {
        return "ERR ARG";
    }
    if (static_cast<int>(suite->cases.size()) + count > MAX_CASES) {
        return "ERR CAP";
    }
    for (int i = 0; i < count; i++) {
        std::vector<int> args;
        for (int j = 0; j < suite->arity; j++) {
            args.push_back(gen_point(*suite, i, j));
        }
        Case c;
        c.cid = "C" + std::to_string(suite->next_id);
        c.kind = kind;
        c.weight = 1000 + (i * 375) % 4000;
        c.args = args;
        c.expected = expect_of(args);
        suite->cases.push_back(c);
        suite->next_id += 1;
    }
    return "OK GEN " + std::to_string(count);
}
