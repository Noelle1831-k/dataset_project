#include "app.hpp"

std::string format_rule(const Rule &rule) {
    return std::to_string(rule.rid) + ":" + rule.name + ":" +
           std::to_string(rule.sev) + ":" + std::to_string(rule.cat) + ":" +
           std::to_string(rule.hits) + ":" + std::to_string(rule.en);
}

std::string list_rules(const Store &store) {
    std::vector<Rule> rows = store_ordered(store);
    std::string out = "LIST " + std::to_string(rows.size());
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        out += " " + format_rule(rows[index]);
    }
    return out;
}

std::vector<Rule> match_rules(const Store &store, int cat, int hits) {
    std::vector<Rule> matched;
    std::vector<Rule> rows = store_ordered(store);
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        const Rule &rule = rows[index];
        if (!rule.en) {
            continue;
        }
        if (rule.cat != cat) {
            continue;
        }
        if (hits < rule.hits) {
            continue;
        }
        matched.push_back(rule);
    }
    return matched;
}

std::string scan_payload(const Store &store, const std::string &payload) {
    std::vector<std::pair<int, int> > parsed;
    if (!parse_payload(payload, parsed)) {
        return "ERR BAD_PAYLOAD";
    }
    std::set<int> seen;
    std::vector<Rule> unique;
    for (std::size_t index = 0; index < parsed.size(); index += 1) {
        int cat = parsed[index].first;
        int hits = parsed[index].second;
        std::vector<Rule> matched = match_rules(store, cat, hits);
        for (std::size_t pos = 0; pos < matched.size(); pos += 1) {
            int rid = matched[pos].rid;
            if (seen.find(rid) != seen.end()) {
                continue;
            }
            seen.insert(rid);
            unique.push_back(matched[pos]);
        }
    }
    long long score = 0;
    for (std::size_t index = 0; index < unique.size(); index += 1) {
        score += rule_weight(unique[index]);
    }
    if (score > 10000) {
        score = 10000;
    }
    return "SCAN " + std::to_string(unique.size()) + " " + std::to_string(score);
}

std::vector<int> find_by_name(const Store &store, const std::string &needle) {
    std::vector<int> hits;
    std::vector<Rule> rows = store_ordered(store);
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        if (rows[index].name.find(needle) != std::string::npos) {
            hits.push_back(rows[index].rid);
        }
    }
    return hits;
}
