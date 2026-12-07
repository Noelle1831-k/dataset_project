#include "app.hpp"

namespace app {

std::vector<RankRow> ranked(const Store &store, const std::string &lang_filter, int min_score) {
    std::vector<RankRow> rows;
    for (const CodeFile &record : select_records(store, lang_filter)) {
        Evaluation result = evaluate(record);
        if (result.score < min_score) {
            continue;
        }
        RankRow row;
        row.file_id = record.file_id;
        row.score = result.score;
        row.grade = result.grade;
        row.issues = result.issues;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.file_id < right.file_id;
    });
    return rows;
}

std::vector<std::string> rank_lines(const Store &store, const std::string &lang_filter, int limit, int min_score) {
    std::vector<RankRow> rows = ranked(store, lang_filter, min_score);
    int returned = limit;
    if (returned > static_cast<int>(rows.size())) {
        returned = static_cast<int>(rows.size());
    }
    std::vector<std::string> lines;
    std::ostringstream header;
    header << "RANK " << returned;
    lines.push_back(header.str());
    for (int index = 0; index < returned; index += 1) {
        std::ostringstream item;
        item << "ITEM " << rows[index].file_id << " " << rows[index].score << " " << rows[index].grade;
        lines.push_back(item.str());
    }
    return lines;
}

}  // namespace app
