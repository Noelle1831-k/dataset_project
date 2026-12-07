#include "app.hpp"

static bool compareRows(const Summary &left, const Summary &right) {
    if (left.total != right.total) {
        return left.total > right.total;
    }
    if (left.goals != right.goals) {
        return left.goals > right.goals;
    }
    return left.athId < right.athId;
}

std::vector<Summary> sortRows(std::vector<Summary> rows) {
    std::sort(rows.begin(), rows.end(), compareRows);
    return rows;
}

std::vector<Summary> topRows(Store &store, long long minTotal, int limit) {
    std::vector<Summary> ordered = sortRows(candidates(store, minTotal));
    std::vector<Summary> kept;
    for (std::size_t idx = 0; idx < ordered.size(); ++idx) {
        if (static_cast<int>(idx) >= limit) {
            break;
        }
        kept.push_back(ordered[idx]);
    }
    return kept;
}

std::string formatTop(const std::vector<Summary> &rows) {
    std::string text = "TOP " + std::to_string(rows.size());
    for (std::size_t idx = 0; idx < rows.size(); ++idx) {
        text += "\n";
        text += std::to_string(idx + 1);
        text += " " + rows[idx].athId;
        text += " " + rows[idx].name;
        text += " " + std::to_string(rows[idx].total);
        text += " " + std::to_string(rows[idx].records);
    }
    return text;
}
