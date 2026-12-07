#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::build_query(const map<string, string> &options, Query &query) {
    for (const auto &pair : options) {
        const string &key = pair.first;
        const string &value = pair.second;
        if (key == "status") {
            if (!valid_status(value)) {
                return false;
            }
            query.has_status = true;
            query.status = value;
        } else if (key == "min_minutes" || key == "max_minutes") {
            i64 number = 0;
            if (!to_int(value, 0, 1000000000, number)) {
                return false;
            }
            if (key == "min_minutes") {
                query.has_min = true;
                query.min_minutes = number;
            } else {
                query.has_max = true;
                query.max_minutes = number;
            }
        } else if (key == "sort") {
            if (value != "id" && value != "minutes" && value != "vocab"
                && value != "grammar" && value != "progress") {
                return false;
            }
            query.sort_key = value;
        } else if (key == "dir") {
            if (value != "asc" && value != "desc") {
                return false;
            }
            query.direction = value;
        } else {
            return false;
        }
    }
    return true;
}

bool engine::matches(const Learner &learner, const Query &query) {
    if (query.has_status && learner.status != query.status) {
        return false;
    }
    if (query.has_min && learner.minutes < query.min_minutes) {
        return false;
    }
    if (query.has_max && learner.minutes > query.max_minutes) {
        return false;
    }
    return true;
}

i64 engine::sort_value(const Learner &learner, const string &key) {
    if (key == "minutes") {
        return learner.minutes;
    }
    if (key == "vocab") {
        return learner.vocab;
    }
    if (key == "grammar") {
        return learner.grammar;
    }
    if (key == "progress") {
        return progress_bps(learner);
    }
    return 0;
}

vector<const Learner *> engine::sort_rows(vector<const Learner *> rows,
                                          const string &key,
                                          const string &direction) {
    bool reverse = direction == "desc";
    stable_sort(rows.begin(), rows.end(),
        [key, reverse](const Learner *left, const Learner *right) {
            if (key == "id") {
                return reverse ? left->learner_id > right->learner_id
                               : left->learner_id < right->learner_id;
            }
            i64 left_value = sort_value(*left, key);
            i64 right_value = sort_value(*right, key);
            if (left_value != right_value) {
                return reverse ? left_value > right_value : left_value < right_value;
            }
            return left->learner_id < right->learner_id;
        });
    return rows;
}

vector<const Learner *> engine::select_rows(const vector<const Learner *> &rows,
                                            const Query &query) {
    vector<const Learner *> chosen;
    for (const Learner *learner : rows) {
        if (matches(*learner, query)) {
            chosen.push_back(learner);
        }
    }
    return sort_rows(chosen, query.sort_key, query.direction);
}

i64 engine::metric_value(const Learner &learner, const string &metric) {
    if (metric == "minutes") {
        return learner.minutes;
    }
    if (metric == "vocab") {
        return learner.vocab;
    }
    if (metric == "grammar") {
        return learner.grammar;
    }
    return mastery_bps(learner);
}

vector<const Learner *> engine::leaderboard(const vector<const Learner *> &rows,
                                            const string &metric, i64 limit) {
    vector<const Learner *> ranked = rows;
    stable_sort(ranked.begin(), ranked.end(),
        [metric](const Learner *left, const Learner *right) {
            i64 left_value = metric_value(*left, metric);
            i64 right_value = metric_value(*right, metric);
            if (left_value != right_value) {
                return left_value > right_value;
            }
            return left->learner_id < right->learner_id;
        });
    if (static_cast<i64>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}
