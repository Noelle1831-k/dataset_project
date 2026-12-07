#include "app.hpp"

int id_num(const std::string &cid) {
    if (cid.empty() || cid[0] != 'C') {
        return 0;
    }
    int val = 0;
    for (size_t i = 1; i < cid.size(); i++) {
        char ch = cid[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        val = val * 10 + (ch - '0');
    }
    return val;
}

bool case_less(const Case &a, const Case &b) {
    if (a.weight != b.weight) {
        return a.weight > b.weight;
    }
    return id_num(a.cid) < id_num(b.cid);
}

std::vector<const Case *> sort_cases(const Suite &suite, int kind_filter, int min_weight) {
    std::vector<const Case *> picked;
    for (size_t i = 0; i < suite.cases.size(); i++) {
        const Case &c = suite.cases[i];
        if (kind_filter >= 0 && c.kind != kind_filter) {
            continue;
        }
        if (c.weight < min_weight) {
            continue;
        }
        picked.push_back(&c);
    }
    for (size_t i = 1; i < picked.size(); i++) {
        const Case *key = picked[i];
        size_t j = i;
        while (j > 0 && case_less(*key, *picked[j - 1])) {
            picked[j] = picked[j - 1];
            j -= 1;
        }
        picked[j] = key;
    }
    return picked;
}

std::string format_case(const Case &c) {
    std::string parts;
    for (size_t i = 0; i < c.args.size(); i++) {
        if (i > 0) {
            parts += " ";
        }
        parts += std::to_string(c.args[i]);
    }
    return "CASE " + c.cid + " " + kind_name(c.kind) + " " + std::to_string(c.weight) + " " + parts + " => " + std::to_string(c.expected);
}

std::string op_top(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() != 3) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    int k = 0;
    if (!parse_int(tok[2], k)) {
        return "ERR ARG";
    }
    if (k < 1 || k > 10000) {
        return "ERR ARG";
    }
    std::vector<const Case *> rows = sort_cases(*suite, -1, 0);
    int shown = 0;
    std::string out;
    for (size_t i = 0; i < rows.size(); i++) {
        if (shown >= k) {
            break;
        }
        shown += 1;
        out += "RANK " + std::to_string(shown) + " " + rows[i]->cid + " " + kind_name(rows[i]->kind) + " " + std::to_string(rows[i]->weight) + "\n";
    }
    out += "END TOP " + std::to_string(shown);
    return out;
}
