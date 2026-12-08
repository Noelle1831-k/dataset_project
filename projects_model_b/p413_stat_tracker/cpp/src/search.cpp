#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool textLess(const string& left, const string& right) {
    return left < right;
}

bool allowedFilterSort(const string& value) {
    return value == "score" || value == "id" || value == "name" ||
           value == "goals" || value == "assists" || value == "saves";
}

bool allowedMetric(const string& value) {
    return value == "score" || value == "goals" || value == "assists" ||
           value == "saves";
}

}  // namespace

Status searchFilter(const vector<Player*>& players, const ParsedLine& parsed,
                    FilterResult* result) {
    Status status = lexCheckKeys(parsed, {"sport", "role", "min_score",
                                         "max_score", "sort", "order", "limit"});
    if (status != Status::Ok) {
        return status;
    }
    string sport;
    string role;
    if (lexHas(parsed, "sport") &&
        lexValidateSport(parsed.args.at("sport"), &sport) != Status::Ok) {
        return Status::BadArg;
    }
    if (lexHas(parsed, "role") &&
        lexValidateRole(parsed.args.at("role"), &role) != Status::Ok) {
        return Status::BadArg;
    }
    i64 minimum = 0;
    i64 maximum = 10000000;
    if (lexHas(parsed, "min_score") &&
        lexUint(parsed.args.at("min_score"), 10000000, &minimum) != Status::Ok) {
        return Status::BadArg;
    }
    if (lexHas(parsed, "max_score") &&
        lexUint(parsed.args.at("max_score"), 10000000, &maximum) != Status::Ok) {
        return Status::BadArg;
    }
    if (minimum > maximum) {
        return Status::BadRange;
    }
    string sortKey = lexHas(parsed, "sort") ? parsed.args.at("sort") : "score";
    string order = lexHas(parsed, "order") ? parsed.args.at("order") : "desc";
    if (!allowedFilterSort(sortKey) || (order != "asc" && order != "desc")) {
        return Status::BadArg;
    }
    i64 limit = 100;
    if (lexHas(parsed, "limit") &&
        lexUint(parsed.args.at("limit"), 100, &limit) != Status::Ok) {
        return Status::BadArg;
    }
    vector<Player*> matched;
    for (Player* player : players) {
        if (!sport.empty() && player->sport != sport) {
            continue;
        }
        if (!role.empty() && player->role != role) {
            continue;
        }
        i64 score = domainScore(*player);
        if (score < minimum || score > maximum) {
            continue;
        }
        matched.push_back(player);
    }
    sort(matched.begin(), matched.end(), [&](Player* left, Player* right) {
        i64 primary = 0;
        if (sortKey == "id") {
            primary = textLess(left->pid, right->pid) ? -1 :
                      (textLess(right->pid, left->pid) ? 1 : 0);
        } else if (sortKey == "name") {
            primary = textLess(left->name, right->name) ? -1 :
                      (textLess(right->name, left->name) ? 1 : 0);
        } else {
            primary = domainMetric(*left, sortKey) - domainMetric(*right, sortKey);
        }
        if (primary != 0) {
            return order == "desc" ? primary > 0 : primary < 0;
        }
        return textLess(left->pid, right->pid);
    });
    size_t take = static_cast<size_t>(limit);
    if (take > matched.size()) {
        take = matched.size();
    }
    result->shown.assign(matched.begin(), matched.begin() + static_cast<long>(take));
    result->matched = matched;
    return Status::Ok;
}

Status searchLeaderboard(const vector<Player*>& players, const ParsedLine& parsed,
                         LeaderResult* result) {
    Status status = lexCheckKeys(parsed, {"sport", "metric", "limit"});
    if (status != Status::Ok) {
        return status;
    }
    string sport;
    if (lexHas(parsed, "sport") &&
        lexValidateSport(parsed.args.at("sport"), &sport) != Status::Ok) {
        return Status::BadArg;
    }
    string metric = lexHas(parsed, "metric") ? parsed.args.at("metric") : "score";
    if (!allowedMetric(metric)) {
        return Status::BadArg;
    }
    i64 limit = 5;
    if (lexHas(parsed, "limit") &&
        lexUint(parsed.args.at("limit"), 50, &limit) != Status::Ok) {
        return Status::BadArg;
    }
    vector<Player*> pool;
    for (Player* player : players) {
        if (sport.empty() || player->sport == sport) {
            pool.push_back(player);
        }
    }
    sort(pool.begin(), pool.end(), [&](Player* left, Player* right) {
        i64 leftValue = domainMetric(*left, metric);
        i64 rightValue = domainMetric(*right, metric);
        if (leftValue != rightValue) {
            return leftValue > rightValue;
        }
        return textLess(left->pid, right->pid);
    });
    size_t take = static_cast<size_t>(limit);
    if (take > pool.size()) {
        take = pool.size();
    }
    result->shown.assign(pool.begin(), pool.begin() + static_cast<long>(take));
    result->pool = pool;
    result->metric = metric;
    return Status::Ok;
}

}  // namespace engine
