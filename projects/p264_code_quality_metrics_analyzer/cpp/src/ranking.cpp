#include "app.hpp"

static bool rank_less(const Item *left, const Item *right) {
    int left_score = calc_score(*left);
    int right_score = calc_score(*right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->cx != right->cx) {
        return left->cx < right->cx;
    }
    return left->ident < right->ident;
}

std::vector<const Item *> rank_items(const std::vector<const Item *> &items, int limit) {
    std::vector<const Item *> ordered = items;
    std::sort(ordered.begin(), ordered.end(), rank_less);
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(static_cast<std::size_t>(limit));
    }
    return ordered;
}

std::string rank_line(int position, const Item &item) {
    int score = calc_score(item);
    return "#" + std::to_string(position) + " " + item.ident +
           " score=" + std::to_string(score) + " grade=" + grade_of(score);
}

static int trial_gain(const Item &item, const std::string &field, int value) {
    int base = calc_score(item);
    Item trial = item;
    if (field == "cx") {
        trial.cx = value;
    } else if (field == "dup") {
        trial.dup = value;
    } else if (field == "cov") {
        trial.cov = value;
    } else {
        trial.style = value;
    }
    return calc_score(trial) - base;
}

static bool tip_less(const std::pair<std::string, int> &left,
                     const std::pair<std::string, int> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

std::vector<std::pair<std::string, int> > recommendations(const Item &item) {
    std::vector<std::pair<std::string, int> > candidates;
    candidates.push_back(std::make_pair("SPLIT_MODULE", trial_gain(item, "cx", item.cx / 2)));
    candidates.push_back(std::make_pair("DEDUPE", trial_gain(item, "dup", item.dup - item.dup / 4)));
    int raised = item.cov + 1000;
    if (raised > SCORE_SPAN) {
        raised = SCORE_SPAN;
    }
    candidates.push_back(std::make_pair("ADD_TESTS", trial_gain(item, "cov", raised)));
    candidates.push_back(std::make_pair("FIX_STYLE", trial_gain(item, "style", 0)));
    std::vector<std::pair<std::string, int> > tips;
    for (std::size_t index = 0; index < candidates.size(); index += 1) {
        if (candidates[index].second > 0) {
            tips.push_back(candidates[index]);
        }
    }
    if (tips.empty()) {
        tips.push_back(std::make_pair("MAINTAIN", 0));
        return tips;
    }
    std::sort(tips.begin(), tips.end(), tip_less);
    return tips;
}
