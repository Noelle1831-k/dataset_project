#include "app.hpp"

static long long score_of(Store &store, Experience *exp) {
    int idx = category_index(exp->cat);
    long long weight = idx >= 0 ? store.prefs[idx] : 0;
    return (static_cast<long long>(exp->rating) * (10000 + weight)) / 10000;
}

std::vector<std::string> cmd_recommend(Store &store, History &,
                                       const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (tokens[1] != "ALL" && !valid_category(tokens[1])) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    long long k = 0;
    if (!parse_int(tokens[2], 1, 50, k)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    std::vector<std::pair<long long, std::string>> pairs;
    for (std::size_t i = 0; i < store.exps.size(); i += 1) {
        Experience *exp = &store.exps[i];
        if (!exp->active || exp->seats <= 0) {
            continue;
        }
        if (tokens[1] != "ALL" && exp->cat != tokens[1]) {
            continue;
        }
        pairs.push_back(std::make_pair(score_of(store, exp), exp->eid));
    }
    if (pairs.empty()) {
        return std::vector<std::string>{"ERR EMPTY"};
    }
    std::sort(pairs.begin(), pairs.end(),
              [](const std::pair<long long, std::string> &a,
                 const std::pair<long long, std::string> &b) {
                  if (a.first != b.first) {
                      return a.first > b.first;
                  }
                  return a.second < b.second;
              });
    std::size_t shown = pairs.size();
    if (static_cast<std::size_t>(k) < shown) {
        shown = static_cast<std::size_t>(k);
    }
    std::vector<std::string> lines;
    lines.push_back("RCOUNT " + std::to_string(shown));
    for (std::size_t i = 0; i < shown; i += 1) {
        lines.push_back("RANK " + std::to_string(i + 1) + " " + pairs[i].second +
                        " " + std::to_string(pairs[i].first));
    }
    return lines;
}
