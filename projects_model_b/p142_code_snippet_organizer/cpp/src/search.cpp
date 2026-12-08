#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool srch_matches(const Snippet &snippet, const Query &query) {
    if (query.has_lang && snippet.lang != query.lang) {
        return false;
    }
    if (query.has_tag) {
        if (find(snippet.tags.begin(), snippet.tags.end(), query.tag) == snippet.tags.end()) {
            return false;
        }
    }
    if (snippet.score < query.low || snippet.score > query.high) {
        return false;
    }
    return true;
}

void srch_order(std::vector<Snippet> &rows, const std::string &sort_key, const std::string &order) {
    const bool descending = order == "desc";
    stable_sort(rows.begin(), rows.end(), [&](const Snippet &left, const Snippet &right) {
        if (sort_key == "id") {
            return descending ? right.sid < left.sid : left.sid < right.sid;
        }
        const i64 left_value = sort_key == "size" ? left.size : left.score;
        const i64 right_value = sort_key == "size" ? right.size : right.score;
        if (left_value != right_value) {
            return descending ? right_value < left_value : left_value < right_value;
        }
        return left.sid < right.sid;
    });
}

std::vector<std::string> srch_filter(std::vector<Snippet> rows, const Query &query) {
    vector<Snippet> picked;
    for (const Snippet &row : rows) {
        if (srch_matches(row, query)) {
            picked.push_back(row);
        }
    }
    srch_order(picked, query.sort_key, query.order);
    const int shown = static_cast<int>(picked.size()) < query.limit ? static_cast<int>(picked.size())
                                                                    : query.limit;
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(picked.size()) + " shown=" + to_string(shown));
    for (int index = 0; index < shown; ++index) {
        lines.push_back(to_string(index + 1) + "|" + picked[static_cast<size_t>(index)].stamp());
    }
    return lines;
}

std::vector<std::string> srch_leaderboard(std::vector<Snippet> rows, int top) {
    stable_sort(rows.begin(), rows.end(), [](const Snippet &left, const Snippet &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.sid < right.sid;
    });
    const int shown = static_cast<int>(rows.size()) < top ? static_cast<int>(rows.size()) : top;
    vector<string> lines;
    lines.push_back("LEADERBOARD k=" + to_string(top) + " n=" + to_string(shown));
    for (int index = 0; index < shown; ++index) {
        lines.push_back(to_string(index + 1) + "|" + rows[static_cast<size_t>(index)].rank_row());
    }
    return lines;
}

} // namespace engine
