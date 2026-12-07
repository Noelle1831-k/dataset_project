#include "common.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

Summary engine::metEvaluate(const Event &event) {
    i64 totalMinutes = 0;
    i64 totalComplexity = 0;
    for (const Plan &plan : event.plans) {
        totalMinutes += plan.minutes;
        totalComplexity += plan.complexity;
    }
    const i64 count = static_cast<i64>(event.plans.size());
    i64 complexityBp = 0;
    i64 medianMinutes = 0;
    if (count > 0) {
        complexityBp = (totalComplexity * 10000) / count;
        vector<i64> lengths;
        lengths.reserve(event.plans.size());
        for (const Plan &plan : event.plans) {
            lengths.push_back(plan.minutes);
        }
        sort(lengths.begin(), lengths.end());
        medianMinutes = lengths[static_cast<size_t>(count / 2)];
    }
    return Summary{static_cast<i64>(event.attendees.size()), event.capacity,
                   count, totalMinutes, complexityBp, medianMinutes};
}

vector<string> engine::metRenderSummary(const Event &event,
                                        const Summary &summary) {
    return {"REPORT " + event.id + " attendees=" +
            to_string(summary.attendees) + " capacity=" +
            to_string(summary.capacity) + " plans=" + to_string(summary.plans) +
            " total_minutes=" + to_string(summary.totalMinutes) +
            " complexity_bp=" + to_string(summary.complexityBp) +
            " median_minutes=" + to_string(summary.medianMinutes)};
}
