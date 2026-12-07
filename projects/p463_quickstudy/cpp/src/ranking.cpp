#include "app.hpp"

namespace {
std::string lower_copy(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); ++index) {
        result[index] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[index])));
    }
    return result;
}
}

int ranking_score(const Item &record) {
    int bonus = (600 - record.minutes) / 10;
    return record.rating * 100 + bonus;
}

std::vector<Item> ranking_ranked_records() {
    std::vector<Item> records = g_store.items;
    std::sort(records.begin(), records.end(), [](const Item &left, const Item &right) {
        int left_score = ranking_score(left);
        int right_score = ranking_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.id < right.id;
    });
    return records;
}

std::vector<std::string> ranking_top(const std::string &payload) {
    int limit = 0;
    if (!parse_integer(payload, limit) || limit < 1 || limit > 100) {
        return std::vector<std::string>{"ERR INVALID_LIMIT"};
    }
    std::vector<Item> records = ranking_ranked_records();
    int count = std::min(limit, static_cast<int>(records.size()));
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(count));
    for (int index = 0; index < count; ++index) {
        const Item &record = records[static_cast<std::size_t>(index)];
        lines.push_back("R " + std::to_string(index + 1) + "|" + record.id + "|" +
                        std::to_string(ranking_score(record)));
    }
    return lines;
}

bool ranking_plan_compare(const Item &left, const Item &right) {
    int cross_left = left.rating * right.minutes;
    int cross_right = right.rating * left.minutes;
    if (cross_left != cross_right) {
        return cross_left > cross_right;
    }
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    if (left.minutes != right.minutes) {
        return left.minutes < right.minutes;
    }
    return left.id < right.id;
}

std::vector<std::string> ranking_plan(const std::string &payload) {
    std::vector<std::string> fields = split_fields(payload);
    if (fields.size() != 2) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    if (!valid_category(fields[0])) {
        return std::vector<std::string>{"ERR INVALID_CATEGORY"};
    }
    std::string category = lower_copy(fields[0]);
    int budget = 0;
    if (!parse_integer(fields[1], budget) || budget < 1 || budget > 10000) {
        return std::vector<std::string>{"ERR INVALID_BUDGET"};
    }
    std::vector<Item> candidates;
    for (std::size_t index = 0; index < g_store.items.size(); ++index) {
        if (g_store.items[index].category == category) {
            candidates.push_back(g_store.items[index]);
        }
    }
    std::sort(candidates.begin(), candidates.end(), ranking_plan_compare);
    std::vector<Item> selected;
    int remaining = budget;
    int total_minutes = 0;
    int total_rating = 0;
    for (std::size_t index = 0; index < candidates.size(); ++index) {
        const Item &record = candidates[index];
        if (record.minutes <= remaining) {
            selected.push_back(record);
            remaining -= record.minutes;
            total_minutes += record.minutes;
            total_rating += record.rating;
        }
    }
    std::vector<std::string> lines;
    std::string header = "PLAN " + category + "|" + std::to_string(selected.size());
    lines.push_back(header + "|" + std::to_string(total_minutes) + "|" + std::to_string(total_rating));
    for (std::size_t index = 0; index < selected.size(); ++index) {
        const Item &record = selected[index];
        lines.push_back("P " + record.id + "|" + std::to_string(record.minutes) + "|" +
                        std::to_string(record.rating));
    }
    return lines;
}
