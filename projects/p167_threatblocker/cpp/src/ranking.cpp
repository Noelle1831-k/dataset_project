#include "app.hpp"

int rule_risk(const Rule &rule) {
    return rule.sev * 10 + rule.hits * 2 + rule.en * 50;
}

int rule_weight(const Rule &rule) {
    return rule.sev * 7 + rule.hits * 3 + 20;
}

bool rank_less(const Rule &left, const Rule &right) {
    int left_risk = rule_risk(left);
    int right_risk = rule_risk(right);
    if (left_risk != right_risk) {
        return left_risk > right_risk;
    }
    return left.rid < right.rid;
}

std::vector<Rule> sort_by_risk(const Store &store) {
    std::vector<Rule> rows = store_ordered(store);
    std::sort(rows.begin(), rows.end(), rank_less);
    return rows;
}

std::string top_rules(const Store &store, int k) {
    if (k <= 0) {
        return "ERR BAD_K";
    }
    std::vector<Rule> ranked = sort_by_risk(store);
    int limit = k;
    if (limit > static_cast<int>(ranked.size())) {
        limit = static_cast<int>(ranked.size());
    }
    std::string out = "TOP " + std::to_string(limit);
    for (int index = 0; index < limit; index += 1) {
        const Rule &rule = ranked[index];
        out += " " + std::to_string(rule.rid) + ":" + rule.name + ":" +
               std::to_string(rule_risk(rule));
    }
    return out;
}

int position_of(const Store &store, int rid) {
    std::vector<Rule> ranked = sort_by_risk(store);
    std::size_t index = 0;
    while (index < ranked.size()) {
        if (ranked[index].rid == rid) {
            return static_cast<int>(index) + 1;
        }
        index += 1;
    }
    return 0;
}
