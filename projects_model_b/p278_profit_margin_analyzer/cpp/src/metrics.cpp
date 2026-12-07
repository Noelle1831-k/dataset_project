#include "common.hpp"

using namespace std;
using namespace engine;

i64 MetricsCalculator::meanBps(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return truncDiv(total, static_cast<i64>(values.size()));
}

i64 MetricsCalculator::medianBps(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    vector<i64> data = values;
    sort(data.begin(), data.end());
    const size_t middle = data.size() / 2;
    if (data.size() % 2 == 1) {
        return data[middle];
    }
    return truncDiv(data[middle - 1] + data[middle], 2);
}

i64 MetricsCalculator::percentileBps(const vector<i64> &values, int percentile) const {
    if (values.empty()) {
        return 0;
    }
    vector<i64> data = values;
    sort(data.begin(), data.end());
    const size_t index = ((data.size() - 1) * static_cast<size_t>(percentile)) / 100;
    return data[index];
}

string MetricsCalculator::rollup(const vector<Entity> &entities) const {
    i64 revenue = 0;
    i64 cost = 0;
    vector<i64> margins;
    size_t losses = 0;
    for (const Entity &entity : entities) {
        revenue += entity.revenue;
        cost += entity.cost;
        margins.push_back(entity.bps());
        if (entity.profit() < 0) {
            losses += 1;
        }
    }
    vector<const Entity *> ranked;
    for (const Entity &entity : entities) {
        ranked.push_back(&entity);
    }
    sort(ranked.begin(), ranked.end(), [](const Entity *left, const Entity *right) {
        if (left->bps() != right->bps()) {
            return left->bps() > right->bps();
        }
        return left->id < right->id;
    });
    const Entity *best = ranked.front();
    sort(ranked.begin(), ranked.end(), [](const Entity *left, const Entity *right) {
        if (left->bps() != right->bps()) {
            return left->bps() < right->bps();
        }
        return left->id < right->id;
    });
    const Entity *worst = ranked.front();
    const i64 weighted = marginBps(revenue, cost);
    return "REPORT count=" + to_string(entities.size()) +
           " revenue=" + to_string(revenue) +
           " cost=" + to_string(cost) +
           " profit=" + to_string(revenue - cost) +
           " margin_bps=" + to_string(weighted) +
           " margin_pct=" + formatPct(weighted) +
           " avg_margin_bps=" + to_string(meanBps(margins)) +
           " median_margin_bps=" + to_string(medianBps(margins)) +
           " p90_margin_bps=" + to_string(percentileBps(margins, 90)) +
           " loss_count=" + to_string(losses) +
           " best_id=" + best->id +
           " worst_id=" + worst->id;
}

string MetricsCalculator::single(const Entity &entity) const {
    return "REPORT id=" + entity.id +
           " revenue=" + to_string(entity.revenue) +
           " cost=" + to_string(entity.cost) +
           " profit=" + to_string(entity.profit()) +
           " margin_bps=" + to_string(entity.bps()) +
           " margin_pct=" + formatPct(entity.bps()) +
           " grade=" + entity.grade() +
           " alert=" + entity.alert();
}

Outcome engine::metReport(const Registry &registry, const MetricsCalculator &calculator,
                          const map<string, string> &params) {
    Outcome outcome;
    string error;
    if (lexEnsureKeys(params, {"id"}, error) != Status::Ok) {
        outcome.lines.push_back(error);
        return outcome;
    }
    if (registry.count() == 0) {
        outcome.lines.push_back(statusText(Status::Empty));
        return outcome;
    }
    const auto found = params.find("id");
    if (found == params.end()) {
        outcome.lines.push_back(calculator.rollup(registry.all()));
        return outcome;
    }
    if (!validId(found->second)) {
        outcome.lines.push_back(statusText(Status::BadArg));
        return outcome;
    }
    const Entity *entity = registry.find(found->second);
    if (entity == nullptr) {
        outcome.lines.push_back(statusText(Status::NotFound));
        return outcome;
    }
    outcome.lines.push_back(calculator.single(*entity));
    return outcome;
}
