#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 metric_value(const Plan& plan, const string& metric) {
    const PlanTotals totals = plan_totals(plan);
    if (metric == "VOLUME") {
        return totals.volume;
    }
    if (metric == "STRAIN") {
        return totals.strain;
    }
    return static_cast<i64>(totals.count);
}
}

vector<RankRow> engine::rank_plans(Registry& registry, const string& sport,
                                   const string& metric, int limit) {
    vector<RankRow> rows;
    for (Plan* plan : registry.by_sport(sport)) {
        rows.push_back({plan, metric_value(*plan, metric)});
    }
    sort(rows.begin(), rows.end(), [](const RankRow& left, const RankRow& right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.plan->id < right.plan->id;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<const Session*> engine::filter_sessions(const Plan& plan,
                                               i64 minimum_strain) {
    vector<const Session*> selected;
    for (const Session& session : plan.sessions) {
        if (session.strain >= minimum_strain) {
            selected.push_back(&session);
        }
    }
    return selected;
}

map<string, int> engine::sport_summary(Registry& registry) {
    map<string, int> counts;
    for (Plan* plan : registry.all_plans()) {
        counts[plan->sport] += 1;
    }
    return counts;
}
