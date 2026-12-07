#include "common.hpp"

namespace engine {

bool matches(const Operative &row, const std::string &status, i64 minSkill) {
    if (status != "ALL" && row.status != status) {
        return false;
    }
    return row.skill >= minSkill;
}

int compareRows(const Operative &left, const Operative &right,
                const std::string &sortKey) {
    if (sortKey == "skill") {
        if (left.skill != right.skill) {
            return left.skill > right.skill ? -1 : 1;
        }
    } else if (sortKey == "score") {
        if (left.score != right.score) {
            return left.score > right.score ? -1 : 1;
        }
    }
    if (left.oid == right.oid) {
        return 0;
    }
    return left.oid < right.oid ? -1 : 1;
}

std::vector<Operative *> sortRows(std::vector<Operative *> rows,
                                  const std::string &sortKey) {
    std::stable_sort(rows.begin(), rows.end(),
                     [&sortKey](Operative *left, Operative *right) {
                         return compareRows(*left, *right, sortKey) < 0;
                     });
    return rows;
}

std::vector<Operative *> selectRows(Registry &registry,
                                    const std::string &status, i64 minSkill,
                                    const std::string &sortKey, bool hasLimit,
                                    i64 limit) {
    std::vector<Operative *> picked;
    for (Operative *row : registry.rows()) {
        if (matches(*row, status, minSkill)) {
            picked.push_back(row);
        }
    }
    std::vector<Operative *> ordered = sortRows(picked, sortKey);
    if (hasLimit && limit >= 0 && static_cast<size_t>(limit) < ordered.size()) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

bool statusIsValid(const std::string &status) {
    if (status == "ALL") {
        return true;
    }
    return status == STATUS_READY || status == STATUS_DEPLOYED ||
           status == STATUS_KIA;
}

i64 lowerMedian(std::vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    const size_t index = (values.size() - 1) / 2;
    return values[index];
}

i64 spreadOf(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 low = values[0];
    i64 high = values[0];
    for (const i64 value : values) {
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    return high - low;
}

}  // namespace engine
