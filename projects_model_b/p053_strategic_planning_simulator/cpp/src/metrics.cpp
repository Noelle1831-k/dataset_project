#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace metrics {

i64 median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile(vector<i64> values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    i64 rank = (percent * static_cast<i64>(values.size()) + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    return values[static_cast<size_t>(rank - 1)];
}

Rollup score_rollup(const vector<Plan*>& plans) {
    Rollup result;
    if (plans.empty()) {
        return result;
    }
    vector<i64> values;
    i64 total = 0;
    for (Plan* plan : plans) {
        i64 score = domain::score_plan(*plan);
        values.push_back(score);
        total += score;
    }
    result.mean = total / static_cast<i64>(values.size());
    result.median = median(values);
    result.p90 = percentile(values, 90);
    return result;
}

string render_score(const Plan& plan) {
    i64 score = domain::score_plan(plan);
    ostringstream output;
    output << "SCORE id=" << plan.pid << " score=" << score
           << " grade=" << domain::grade_for(score)
           << " status=" << domain::plan_status(plan)
           << " ratio_bp=" << domain::ratio_bp(plan);
    return output.str();
}

string render_state(const Plan& plan) {
    ostringstream output;
    output << "PLAN id=" << plan.pid << " sector=" << plan.sector
           << " priority=" << plan.priority << " cost=" << plan.cost
           << " progress=" << plan.progress << " spent=" << plan.spent
           << " status=" << domain::plan_status(plan);
    return output.str();
}

}
}
