#include "app.hpp"

std::string format_mod(const Item &item) {
    int score = calc_score(item);
    std::string line = "MOD " + item.ident + " " + item.name;
    line += " loc=" + std::to_string(item.loc);
    line += " cx=" + std::to_string(item.cx);
    line += " dup=" + std::to_string(item.dup);
    line += " cov=" + std::to_string(item.cov);
    line += " style=" + std::to_string(item.style);
    line += " score=" + std::to_string(score);
    line += " grade=" + grade_of(score);
    line += " flags=" + flags_text(item);
    return line;
}

std::vector<const Item *> filter_by_score(const std::vector<const Item *> &items, int min_score) {
    if (min_score <= 0) {
        return items;
    }
    std::vector<const Item *> kept;
    for (std::size_t index = 0; index < items.size(); index += 1) {
        if (calc_score(*items[index]) >= min_score) {
            kept.push_back(items[index]);
        }
    }
    return kept;
}

static bool ident_less(const Item *left, const Item *right) {
    return left->ident < right->ident;
}

std::vector<const Item *> scan_range(const std::vector<const Item *> &items,
                                     const std::string &field, int low, int high) {
    std::vector<const Item *> selected;
    if (!numeric_field(field)) {
        return selected;
    }
    for (std::size_t index = 0; index < items.size(); index += 1) {
        int value = metric_value(*items[index], field);
        if (value >= low && value <= high) {
            selected.push_back(items[index]);
        }
    }
    std::sort(selected.begin(), selected.end(), ident_less);
    return selected;
}
