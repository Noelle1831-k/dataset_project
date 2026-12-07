#include "app.hpp"

#include <algorithm>

namespace app {
namespace {

bool rank_less(const Snippet &left, const Snippet &right) {
    int left_score = relevance(left);
    int right_score = relevance(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.size != right.size) {
        return left.size < right.size;
    }
    return left.sid < right.sid;
}

}

int relevance(const Snippet &item) {
    return item.score * 100 + item.uses * 7 +
        static_cast<int>(item.tags.size()) * 3 - item.size / 10;
}

std::vector<Snippet> rank_items(Store &store, const std::string &tag,
    int limit) {
    std::vector<Snippet> rows;
    for (const auto &item : store.items) {
        if (tag == "*") {
            rows.push_back(item);
            continue;
        }
        bool found = false;
        for (const auto &value : item.tags) {
            if (value == tag) {
                found = true;
                break;
            }
        }
        if (found) {
            rows.push_back(item);
        }
    }
    std::sort(rows.begin(), rows.end(), rank_less);
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(limit);
    }
    return rows;
}

std::vector<std::string> format_rank(const std::vector<Snippet> &rows) {
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(rows.size()));
    int position = 1;
    for (const auto &item : rows) {
        lines.push_back("POS " + std::to_string(position) + " " + item.sid +
            " " + std::to_string(relevance(item)) + " " +
            std::to_string(item.uses));
        position += 1;
    }
    return lines;
}

}
