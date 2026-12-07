#include "common.hpp"

namespace engine {
namespace {

bool id_before(const Kingdom& left, const Kingdom& right) {
    return left.kid < right.kid;
}

}  // namespace

std::optional<SortOrder> parse_sort(const std::string& value) {
    if (value == "score") {
        return SortOrder::Score;
    }
    if (value == "troops") {
        return SortOrder::Troops;
    }
    if (value == "id") {
        return SortOrder::Id;
    }
    return std::nullopt;
}

std::vector<Kingdom> active_kingdoms(const Registry& registry) {
    std::vector<Kingdom> rows;
    for (const Kingdom& kingdom : registry.snapshot()) {
        if (kingdom.status == kActive) {
            rows.push_back(kingdom);
        }
    }
    return rows;
}

std::vector<Kingdom> sort_kingdoms(std::vector<Kingdom> rows, SortOrder order) {
    if (order == SortOrder::Id) {
        std::sort(rows.begin(), rows.end(), id_before);
        return rows;
    }
    if (order == SortOrder::Troops) {
        std::sort(rows.begin(), rows.end(), [](const Kingdom& left, const Kingdom& right) {
            if (left.troops != right.troops) {
                return left.troops > right.troops;
            }
            return left.kid < right.kid;
        });
        return rows;
    }
    std::sort(rows.begin(), rows.end(), [](const Kingdom& left, const Kingdom& right) {
        const i64 left_score = kingdom_score(left);
        const i64 right_score = kingdom_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.kid < right.kid;
    });
    return rows;
}

std::pair<std::size_t, std::vector<Kingdom>> leaderboard(const Registry& registry,
                                                        SortOrder order, i64 limit) {
    std::vector<Kingdom> rows = active_kingdoms(registry);
    const std::size_t total = rows.size();
    rows = sort_kingdoms(std::move(rows), order);
    const std::size_t keep = std::min(rows.size(), static_cast<std::size_t>(limit));
    rows.resize(keep);
    return {total, rows};
}

}  // namespace engine
