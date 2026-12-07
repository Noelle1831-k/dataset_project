#include "common.hpp"

using namespace std;
using namespace engine;

Query::Query(const Args &args) {
    noExtraArgs(args, {"filter", "sort", "order", "limit"});
    filter_ = choiceArg(args, "filter", "all", {"all", "alive", "destroyed", "critical"});
    sortKey_ = choiceArg(args, "sort", "id", {"id", "hull", "threat", "bounty"});
    order_ = choiceArg(args, "order", "asc", {"asc", "desc"});
    limit_ = intArg(args, "limit", 10, 1, 50);
}

bool Query::accepts(const Enemy &enemy) const {
    if (filter_ == "alive") {
        return enemy.hull > 0;
    }
    if (filter_ == "destroyed") {
        return enemy.hull <= 0;
    }
    if (filter_ == "critical") {
        return enemy.hull > 0 && enemy.hull <= enemy.threat * 5;
    }
    return true;
}

vector<Enemy> Query::matches(const vector<Enemy> &enemies) const {
    vector<Enemy> result;
    for (const Enemy &enemy : enemies) {
        if (accepts(enemy)) {
            result.push_back(enemy);
        }
    }
    return result;
}

vector<Enemy> Query::rank(const vector<Enemy> &enemies) const {
    vector<Enemy> rows = matches(enemies);
    sort(rows.begin(), rows.end(), [this](const Enemy &left, const Enemy &right) {
        if (sortKey_ == "id") {
            return order_ == "asc" ? left.id < right.id : left.id > right.id;
        }
        i64 first = sortKey_ == "hull" ? left.hull
            : (sortKey_ == "threat" ? left.threat : left.bounty);
        i64 second = sortKey_ == "hull" ? right.hull
            : (sortKey_ == "threat" ? right.threat : right.bounty);
        if (first != second) {
            return order_ == "asc" ? first < second : first > second;
        }
        return left.id < right.id;
    });
    return rows;
}

vector<Enemy> Query::select(const vector<Enemy> &enemies) const {
    vector<Enemy> rows = rank(enemies);
    if (static_cast<i64>(rows.size()) > limit_) {
        rows.resize(static_cast<size_t>(limit_));
    }
    return rows;
}
