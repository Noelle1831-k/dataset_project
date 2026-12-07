#include "app.hpp"

namespace drift {

std::vector<QueryRow> rankRows(const Session &session, long long minScore) {
    std::vector<QueryRow> rows = collectRows(session, minScore);
    std::sort(rows.begin(), rows.end(), [](const QueryRow &left, const QueryRow &right) {
        if (left.best != right.best) {
            return left.best > right.best;
        }
        return left.id < right.id;
    });
    return rows;
}

std::vector<std::string> topLines(const Session &session, int limit, long long minScore) {
    std::vector<QueryRow> rows = rankRows(session, minScore);
    const int visible = std::min(limit, static_cast<int>(rows.size()));
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(visible));
    for (int index = 0; index < visible; ++index) {
        const QueryRow &row = rows[static_cast<std::size_t>(index)];
        lines.push_back(row.id + " " + std::to_string(row.best) + " " + std::to_string(row.count));
    }
    return lines;
}

}  // namespace drift
