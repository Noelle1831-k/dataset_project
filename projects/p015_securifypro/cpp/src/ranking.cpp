#include "app.hpp"

#include <algorithm>

int risk_score(const Record &record, const std::map<std::string, int> &occurrences) {
    int base = record.severity * category_weight(record.category);
    int repeat = 0;
    std::map<std::string, int>::const_iterator found = occurrences.find(record.source);
    if (found != occurrences.end()) {
        repeat = found->second * 7;
    }
    return base + repeat + record.id % 5;
}

std::vector<Ranked> ranked_records(const std::vector<Record> &records,
                                   const std::map<std::string, int> &occurrences,
                                   int limit) {
    std::vector<Ranked> decorated;
    for (const Record &record : records) {
        Ranked entry;
        entry.record = record;
        entry.score = risk_score(record, occurrences);
        decorated.push_back(entry);
    }
    std::sort(decorated.begin(), decorated.end(), [](const Ranked &left, const Ranked &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.record.severity != right.record.severity) {
            return left.record.severity > right.record.severity;
        }
        return left.record.id < right.record.id;
    });
    if (static_cast<int>(decorated.size()) > limit) {
        decorated.resize(static_cast<std::size_t>(limit));
    }
    return decorated;
}

Plan plan_response(const std::vector<Record> &records,
                   const std::map<std::string, int> &occurrences, int capacity) {
    std::vector<Record> items = records;
    std::sort(items.begin(), items.end(), [](const Record &left, const Record &right) {
        return left.id < right.id;
    });
    int count = static_cast<int>(items.size());
    std::vector<int> dp(static_cast<std::size_t>(capacity + 1), 0);
    std::vector<std::vector<bool>> take(static_cast<std::size_t>(count),
                                        std::vector<bool>(static_cast<std::size_t>(capacity + 1), false));
    for (int index = 0; index < count; index += 1) {
        const Record &record = items[static_cast<std::size_t>(index)];
        int cost = (record.severity + 9) / 10;
        int value = risk_score(record, occurrences);
        int current = capacity;
        while (current >= cost) {
            int candidate = dp[static_cast<std::size_t>(current - cost)] + value;
            if (candidate > dp[static_cast<std::size_t>(current)]) {
                dp[static_cast<std::size_t>(current)] = candidate;
                take[static_cast<std::size_t>(index)][static_cast<std::size_t>(current)] = true;
            }
            current -= 1;
        }
    }
    Plan plan;
    plan.value = dp[static_cast<std::size_t>(capacity)];
    int cursor = capacity;
    int index = count - 1;
    while (index >= 0) {
        if (take[static_cast<std::size_t>(index)][static_cast<std::size_t>(cursor)]) {
            const Record &record = items[static_cast<std::size_t>(index)];
            plan.chosen.push_back(record.id);
            cursor -= (record.severity + 9) / 10;
        }
        index -= 1;
    }
    std::sort(plan.chosen.begin(), plan.chosen.end());
    for (int record_id : plan.chosen) {
        for (const Record &record : items) {
            if (record.id == record_id) {
                plan.cost += (record.severity + 9) / 10;
                break;
            }
        }
    }
    return plan;
}
