#include "common.hpp"

using namespace std;

namespace engine {

bool srch_compare(const std::string &op, i64 left, i64 right) {
    if (op == "EQ") {
        return left == right;
    }
    if (op == "NE") {
        return left != right;
    }
    if (op == "LT") {
        return left < right;
    }
    if (op == "LE") {
        return left <= right;
    }
    if (op == "GT") {
        return left > right;
    }
    return left >= right;
}

std::vector<Record> srch_rank(std::vector<Record> records) {
    std::sort(records.begin(), records.end(), [](const Record &left, const Record &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.rid < right.rid;
    });
    return records;
}

std::vector<Record> srch_filter(const Registry &registry, const std::string &kind,
                                const std::string &status, const std::string &op, i64 target) {
    std::vector<Record> picked;
    for (const Record &record : registry.records()) {
        if (kind != SCOPE_ALL && record.kind != kind) {
            continue;
        }
        if (status != SCOPE_ALL && record.status != status) {
            continue;
        }
        if (srch_compare(op, record.value, target)) {
            picked.push_back(record);
        }
    }
    return srch_rank(picked);
}

std::vector<std::pair<i64, Record>> srch_leaderboard(const Registry &registry, i64 limit,
                                                     const std::string &kind) {
    const i64 cap = limit < LEADERBOARD_CAP ? limit : LEADERBOARD_CAP;
    std::vector<Record> pool;
    for (const Record &record : registry.active()) {
        if (kind == SCOPE_ALL || record.kind == kind) {
            pool.push_back(record);
        }
    }
    std::vector<Record> ordered = srch_rank(pool);
    std::vector<std::pair<i64, Record>> rows;
    for (size_t index = 0; index < ordered.size() && static_cast<i64>(index) < cap; ++index) {
        rows.emplace_back(static_cast<i64>(index) + 1, ordered[index]);
    }
    return rows;
}

std::vector<std::string> srch_render_filter(const std::vector<Record> &records) {
    std::vector<std::string> lines;
    lines.push_back("FILTER " + std::to_string(static_cast<i64>(records.size())));
    for (const Record &record : records) {
        lines.push_back(std::to_string(record.rid) + " " + record.name + " " + record.kind +
                        " " + std::to_string(record.value) + " " + record.status);
    }
    return lines;
}

std::vector<std::string> srch_render_leaderboard(
    const std::vector<std::pair<i64, Record>> &rows) {
    std::vector<std::string> lines;
    lines.push_back("LEADERBOARD " + std::to_string(static_cast<i64>(rows.size())));
    for (const auto &row : rows) {
        lines.push_back(std::to_string(row.first) + " " + std::to_string(row.second.rid) + " " +
                        row.second.name + " " + std::to_string(row.second.value));
    }
    return lines;
}

i64 srch_kind_total(const Registry &registry, const std::string &kind) {
    i64 total = 0;
    for (const Record &record : registry.active()) {
        if (kind == SCOPE_ALL || record.kind == kind) {
            total += record.value;
        }
    }
    return total;
}

bool srch_is_kind(const std::string &token) {
    if (token == SCOPE_ALL) {
        return true;
    }
    for (const std::string &kind : KINDS) {
        if (token == kind) {
            return true;
        }
    }
    return false;
}

}  // namespace engine
