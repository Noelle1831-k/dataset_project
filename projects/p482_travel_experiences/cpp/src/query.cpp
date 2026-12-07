#include "app.hpp"

std::vector<std::string> cmd_find(Store &store, History &,
                                  const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (tokens[1] != "ALL" && !valid_category(tokens[1])) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    long long max_cost = 0;
    long long min_rating = 0;
    long long limit = 0;
    if (!parse_int(tokens[2], 0, 100000000, max_cost) ||
        !parse_int(tokens[3], 0, 10000, min_rating) ||
        !parse_int(tokens[4], 0, 50, limit)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    std::vector<Experience *> hits;
    for (std::size_t i = 0; i < store.exps.size(); i += 1) {
        Experience *exp = &store.exps[i];
        if (!exp->active) {
            continue;
        }
        if (tokens[1] != "ALL" && exp->cat != tokens[1]) {
            continue;
        }
        if (exp->cost > max_cost || exp->rating < min_rating) {
            continue;
        }
        hits.push_back(exp);
    }
    std::sort(hits.begin(), hits.end(), [](Experience *a, Experience *b) {
        if (a->rating != b->rating) {
            return a->rating > b->rating;
        }
        if (a->cost != b->cost) {
            return a->cost < b->cost;
        }
        return a->eid < b->eid;
    });
    std::size_t shown = hits.size();
    if (static_cast<std::size_t>(limit) < shown) {
        shown = static_cast<std::size_t>(limit);
    }
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(shown));
    for (std::size_t i = 0; i < shown; i += 1) {
        lines.push_back(hits[i]->line());
    }
    return lines;
}
