#include "app.hpp"

#include <algorithm>

std::vector<RankRow> ranked_rooms(const Store &store, long long limit) {
    std::vector<RankRow> rows;
    for (const auto &entry : store.rooms) {
        UsageRow usage = room_usage(store, entry.first);
        RankRow row;
        row.room_id = entry.first;
        row.minutes = usage.minutes;
        row.revenue = usage.revenue;
        row.bookings = usage.bookings;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.minutes != right.minutes) {
            return left.minutes > right.minutes;
        }
        if (left.revenue != right.revenue) {
            return left.revenue > right.revenue;
        }
        return left.room_id < right.room_id;
    });
    if (limit >= 0 && static_cast<size_t>(limit) < rows.size()) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

std::vector<std::string> format_rank(const std::vector<RankRow> &rows) {
    std::vector<std::string> lines;
    lines.push_back("OK RANK " + std::to_string(rows.size()));
    long long position = 0;
    for (const RankRow &row : rows) {
        position += 1;
        lines.push_back("R " + std::to_string(position) + " " +
                        std::to_string(row.room_id) + " " +
                        std::to_string(row.minutes) + " " +
                        std::to_string(row.bookings) + " " +
                        std::to_string(row.revenue));
    }
    return lines;
}
