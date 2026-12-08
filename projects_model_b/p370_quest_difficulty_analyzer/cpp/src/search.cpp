#include "common.hpp"

namespace engine {
using namespace std;

static bool bounded(const Fields &fields, const string &name, i64 low, i64 high, i64 &value) {
    auto found = fields.find(name);
    if (found == fields.end()) return false;
    value = lexInteger(found->second);
    if (value < low || value > high) throw DomainError("RANGE", name + " outside bounds");
    return true;
}

static bool matches(const Quest &quest, const Fields &fields) {
    auto id = fields.find("id");
    if (id != fields.end() && quest.id != id->second) return false;
    i64 tier = 0;
    if (bounded(fields, "tier", 1, 5, tier) && quest.tier != tier) return false;
    i64 minimum = 0;
    i64 maximum = 0;
    bool hasMin = bounded(fields, "min", 0, 10000, minimum);
    bool hasMax = bounded(fields, "max", 0, 10000, maximum);
    if (hasMin && quest.score() < minimum) return false;
    if (hasMax && quest.score() > maximum) return false;
    return true;
}

vector<Quest> srchFilter(const vector<Quest> &quests, const Fields &fields) {
    string mode = fields.count("sort") ? fields.at("sort") : "id";
    string order = fields.count("order") ? fields.at("order") : "asc";
    if ((mode != "id" && mode != "score" && mode != "enemy") ||
        (order != "asc" && order != "desc")) {
        throw DomainError("BAD_ARG", "bad sort or order");
    }
    vector<Quest> rows;
    for (const Quest &quest : quests) {
        if (matches(quest, fields)) rows.push_back(quest);
    }
    sort(rows.begin(), rows.end(), [&](const Quest &left, const Quest &right) {
        if (mode == "id") {
            return order == "desc" ? left.id > right.id : left.id < right.id;
        }
        i64 leftValue = mode == "score" ? left.score() : left.enemy;
        i64 rightValue = mode == "score" ? right.score() : right.enemy;
        if (leftValue != rightValue) {
            return order == "desc" ? leftValue > rightValue : leftValue < rightValue;
        }
        return left.id < right.id;
    });
    i64 top = 0;
    if (bounded(fields, "top", 1, 100, top) && static_cast<i64>(rows.size()) > top) {
        rows.resize(static_cast<size_t>(top));
    }
    return rows;
}

vector<Quest> srchLeaderboard(const vector<Quest> &quests, i64 k) {
    vector<Quest> rows = quests;
    sort(rows.begin(), rows.end(), [](const Quest &left, const Quest &right) {
        if (left.score() != right.score()) return left.score() > right.score();
        return left.id < right.id;
    });
    if (static_cast<i64>(rows.size()) > k) rows.resize(static_cast<size_t>(k));
    return rows;
}
} // namespace engine
