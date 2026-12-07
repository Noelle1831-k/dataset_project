#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::median_value(vector<i64> values) {
    sort(values.begin(), values.end());
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

i64 engine::percentile90(vector<i64> values) {
    sort(values.begin(), values.end());
    size_t index = ((values.size() - 1) * 90) / 100;
    return values[index];
}

MetricBundle engine::evaluate_metrics(const vector<Session> &items) {
    MetricBundle bundle;
    bundle.count = static_cast<i64>(items.size());
    vector<i64> scores;
    for (const Session &session : items) {
        bundle.planned += session.minutes;
        bundle.actual += session.actual;
        if (session.status == "completed") {
            bundle.completed += 1;
        }
        scores.push_back(session.score);
    }
    i64 total = 0;
    for (i64 score : scores) {
        total += score;
    }
    bundle.mean = bundle.count > 0 ? total / bundle.count : 0;
    bundle.median = median_value(scores);
    bundle.p90 = percentile90(scores);
    bundle.best = *max_element(scores.begin(), scores.end());
    return bundle;
}

vector<string> engine::render_report(const Registry &registry, const string &lang) {
    vector<Session> items = registry.by_lang(lang);
    if (items.empty()) {
        throw EngineError(Status::Empty, "EMPTY");
    }
    MetricBundle stats = evaluate_metrics(items);
    return {
        "LANG " + lang + " COUNT " + to_string(stats.count),
        "MINUTES planned=" + to_string(stats.planned) + " actual=" + to_string(stats.actual),
        "SCORE mean=" + to_string(stats.mean) + " median=" + to_string(stats.median)
            + " p90=" + to_string(stats.p90) + " best=" + to_string(stats.best),
        "STATUS completed=" + to_string(stats.completed)
            + " planned=" + to_string(stats.count - stats.completed),
    };
}
