#include "app.hpp"

struct Row {
    int id;
    std::string name;
    int score;
    int loot;
    int defense;
};

int target_score(const Target &target) {
    return target.loot * 100 / (target.defense + 1);
}

static bool row_less(const Row &left, const Row &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

std::vector<std::string> ranking_rank(const Kingdom &k, int limit) {
    std::vector<Row> rows;
    for (std::size_t index = 0; index < k.targets.size(); index += 1) {
        const Target &target = k.targets[index];
        if (target.conquered) {
            continue;
        }
        Row row;
        row.id = target.id;
        row.name = target.name;
        row.score = target_score(target);
        row.loot = target.loot;
        row.defense = target.defense;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), row_less);
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        if (static_cast<int>(lines.size()) >= limit) {
            break;
        }
        const Row &row = rows[index];
        std::string line = "RANK " + std::to_string(index + 1);
        line += " id=" + std::to_string(row.id);
        line += " name=" + row.name;
        line += " score=" + std::to_string(row.score);
        line += " loot=" + std::to_string(row.loot);
        line += " defense=" + std::to_string(row.defense);
        lines.push_back(line);
    }
    if (lines.empty()) {
        return std::vector<std::string>{"RANK EMPTY"};
    }
    return lines;
}
