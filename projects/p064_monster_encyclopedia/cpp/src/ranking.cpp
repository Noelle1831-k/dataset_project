#include "app.hpp"

bool rank_less(const Monster &left, const Monster &right, const std::string &mode) {
    if (mode == "threat") {
        int left_score = threat_score(left);
        int right_score = threat_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.mid < right.mid;
    }
    if (mode == "reward") {
        if (left.reward != right.reward) {
            return left.reward > right.reward;
        }
        return left.mid < right.mid;
    }
    if (mode == "tier") {
        if (left.tier != right.tier) {
            return left.tier > right.tier;
        }
        if (left.reward != right.reward) {
            return left.reward > right.reward;
        }
        return left.mid < right.mid;
    }
    if (mode == "name") {
        if (left.name != right.name) {
            return left.name < right.name;
        }
        return left.mid < right.mid;
    }
    return left.mid < right.mid;
}

std::vector<const Monster *> rank_order(const std::vector<const Monster *> &rows,
                                        const std::string &mode) {
    std::vector<const Monster *> ordered = rows;
    std::sort(ordered.begin(), ordered.end(),
              [&mode](const Monster *left, const Monster *right) {
                  return rank_less(*left, *right, mode);
              });
    return ordered;
}

std::vector<const Monster *> rank_top(const std::vector<const Monster *> &rows,
                                      const std::string &mode, int limit) {
    std::vector<const Monster *> ordered = rank_order(rows, mode);
    if (limit <= 0 || limit >= static_cast<int>(ordered.size())) {
        return ordered;
    }
    ordered.resize(static_cast<size_t>(limit));
    return ordered;
}
