#include "common.hpp"

using namespace std;
using namespace engine;

static constexpr i64 FILTER_MIN = -1000000000;
static constexpr i64 FILTER_MAX = 1000000000;
static constexpr i64 DEFAULT_LIMIT = 100;
static constexpr i64 MAX_LIMIT = 1000;

static i64 metricValue(const Entity &entity, const string &metric) {
    if (metric == "revenue") {
        return entity.revenue;
    }
    if (metric == "profit") {
        return entity.profit();
    }
    if (metric == "margin") {
        return entity.bps();
    }
    return entity.profit();
}

static vector<const Entity *> ordered(const vector<Entity> &source,
                                      const string &sortKey, const string &order) {
    vector<const Entity *> items;
    for (const Entity &entity : source) {
        items.push_back(&entity);
    }
    const bool descending = order == "desc";
    sort(items.begin(), items.end(), [&](const Entity *left, const Entity *right) {
        if (sortKey == "id") {
            if (left->id == right->id) {
                return false;
            }
            return descending ? left->id > right->id : left->id < right->id;
        }
        const i64 delta = metricValue(*left, sortKey) - metricValue(*right, sortKey);
        if (delta != 0) {
            return descending ? delta > 0 : delta < 0;
        }
        return left->id < right->id;
    });
    return items;
}

static string renderRow(const Entity &entity) {
    return "ROW id=" + entity.id +
           " revenue=" + to_string(entity.revenue) +
           " cost=" + to_string(entity.cost) +
           " profit=" + to_string(entity.profit()) +
           " margin_bps=" + to_string(entity.bps()) +
           " grade=" + entity.grade();
}

Outcome engine::srchFilter(const Registry &registry,
                           const map<string, string> &params) {
    Outcome outcome;
    string error;
    if (lexEnsureKeys(params, {"min_bps", "max_bps", "sort", "order", "limit"},
                      error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    i64 minimum = FILTER_MIN;
    i64 maximum = FILTER_MAX;
    if (lexReadInt(params, "min_bps", FILTER_MIN, false, FILTER_MIN, FILTER_MAX,
                   minimum, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    if (lexReadInt(params, "max_bps", FILTER_MAX, false, FILTER_MIN, FILTER_MAX,
                   maximum, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    if (minimum > maximum) {
        outcome.lines.push_back(statusText(Status::Bounds));
        return outcome;
    }
    string sortKey = "id";
    string order = "asc";
    if (lexReadChoice(params, "sort", {"margin", "revenue", "profit", "id"},
                      "id", sortKey, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    if (lexReadChoice(params, "order", {"asc", "desc"}, "asc", order, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    i64 limit = DEFAULT_LIMIT;
    if (lexReadInt(params, "limit", DEFAULT_LIMIT, false, 1, MAX_LIMIT,
                   limit, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    if (registry.count() == 0) {
        outcome.lines.push_back(statusText(Status::Empty));
        return outcome;
    }
    const vector<const Entity *> ranked = ordered(registry.all(), sortKey, order);
    vector<const Entity *> selected;
    for (const Entity *entity : ranked) {
        if (minimum <= entity->bps() && entity->bps() <= maximum) {
            selected.push_back(entity);
        }
    }
    if (selected.empty()) {
        outcome.lines.push_back(statusText(Status::Empty));
        return outcome;
    }
    outcome.lines.push_back("FILTER count=" + to_string(selected.size()));
    for (size_t index = 0; index < selected.size() && static_cast<i64>(index) < limit;
         ++index) {
        outcome.lines.push_back(renderRow(*selected[index]));
    }
    return outcome;
}

Outcome engine::srchLeaderboard(const Registry &registry,
                                const map<string, string> &params) {
    Outcome outcome;
    string error;
    if (lexEnsureKeys(params, {"top", "metric", "order"}, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    i64 top = 3;
    if (lexReadInt(params, "top", 3, false, 1, 100, top, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    string metric = "margin";
    string order = "desc";
    if (lexReadChoice(params, "metric", {"margin", "profit", "revenue"}, "margin",
                      metric, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    if (lexReadChoice(params, "order", {"asc", "desc"}, "desc", order, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    if (registry.count() == 0) {
        outcome.lines.push_back(statusText(Status::Empty));
        return outcome;
    }
    const vector<const Entity *> ranked = ordered(registry.all(), metric, order);
    const size_t shown = min(ranked.size(), static_cast<size_t>(top));
    outcome.lines.push_back("LEADERBOARD metric=" + metric + " order=" + order +
                            " count=" + to_string(shown));
    for (size_t index = 0; index < shown; ++index) {
        const Entity &entity = *ranked[index];
        outcome.lines.push_back("RANK rank=" + to_string(index + 1) +
                                " id=" + entity.id +
                                " value=" + to_string(metricValue(entity, metric)));
    }
    return outcome;
}
