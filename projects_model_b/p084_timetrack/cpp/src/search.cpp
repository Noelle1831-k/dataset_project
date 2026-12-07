#include "common.hpp"

using namespace std;
using namespace engine;

vector<Activity> engine::selectActivities(
    const vector<Activity> &entries, const string *category, i64 low, i64 high) {
    vector<Activity> selected;
    for (const Activity &activity : entries) {
        if (category != nullptr && activity.category != *category) {
            continue;
        }
        if (activity.minutes < low || activity.minutes > high) {
            continue;
        }
        selected.push_back(activity);
    }
    return selected;
}

vector<Activity> engine::sortActivities(
    const vector<Activity> &entries, const string &field, const string &order) {
    if (field != "id" && field != "minutes" && field != "category") {
        throw LexError(Status::BadArg);
    }
    if (order != "asc" && order != "desc") {
        throw LexError(Status::BadArg);
    }
    vector<Activity> ordered = entries;
    stable_sort(ordered.begin(), ordered.end(), [](const Activity &left, const Activity &right) {
        return left.ident < right.ident;
    });
    int direction = directionFor(order);
    if (field == "minutes") {
        stable_sort(ordered.begin(), ordered.end(),
                    [direction](const Activity &left, const Activity &right) {
            if (left.minutes == right.minutes) {
                return false;
            }
            return direction * (left.minutes < right.minutes ? -1 : 1) < 0;
        });
    } else if (field == "category") {
        stable_sort(ordered.begin(), ordered.end(),
                    [direction](const Activity &left, const Activity &right) {
            return direction * compareText(left.category, right.category) < 0;
        });
    } else if (order == "desc") {
        stable_sort(ordered.begin(), ordered.end(), [](const Activity &left, const Activity &right) {
            return left.ident > right.ident;
        });
    }
    return ordered;
}

vector<CategoryRow> engine::aggregateCategories(const vector<Activity> &entries) {
    map<string, pair<i64, i64>> buckets;
    for (const Activity &activity : entries) {
        auto position = buckets.find(activity.category);
        if (position == buckets.end()) {
            buckets[activity.category] = make_pair(activity.minutes, static_cast<i64>(1));
        } else {
            position->second.first += activity.minutes;
            position->second.second += 1;
        }
    }
    vector<CategoryRow> rows;
    for (const auto &entry : buckets) {
        rows.push_back(CategoryRow{entry.first, entry.second.first, entry.second.second});
    }
    stable_sort(rows.begin(), rows.end(), [](const CategoryRow &left, const CategoryRow &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        return left.category < right.category;
    });
    return rows;
}

Leaderboard engine::rankCategories(const vector<Activity> &entries, size_t limit) {
    Leaderboard board;
    board.groups = aggregateCategories(entries);
    size_t chosen = min(limit, board.groups.size());
    for (size_t index = 0; index < chosen; ++index) {
        board.selected.push_back(board.groups[index]);
    }
    return board;
}

QueryResult engine::runQuery(const vector<Activity> &entries, const string *category,
                             i64 low, i64 high, const string &field,
                             const string &order, size_t limit) {
    vector<Activity> selected = selectActivities(entries, category, low, high);
    vector<Activity> ordered = sortActivities(selected, field, order);
    QueryResult result;
    result.matched = ordered.size();
    size_t chosen = min(limit, ordered.size());
    for (size_t index = 0; index < chosen; ++index) {
        result.rows.push_back(ordered[index]);
    }
    return result;
}
