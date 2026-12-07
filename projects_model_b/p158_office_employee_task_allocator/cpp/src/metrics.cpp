#include "common.hpp"

namespace engine {
using namespace std;

namespace {

i64 meanX100(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total * 100 / static_cast<i64>(values.size());
}

i64 medianX100(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle] * 100;
    }
    return (values[middle - 1] + values[middle]) * 50;
}

i64 percentileX100(vector<i64> values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const i64 index =
        (static_cast<i64>(values.size()) - 1) * percent / 100;
    return values[static_cast<size_t>(index)] * 100;
}

i64 countOutliers(const vector<i64> &loads) {
    const i64 meanLoad = meanX100(loads);
    i64 count = 0;
    for (i64 load : loads) {
        if (load * 100 > meanLoad * 3 / 2) {
            count += 1;
        }
    }
    return count;
}

}  // namespace

vector<string> buildReport(Registry &registry) {
    const Counts counts = registry.counts();
    const i64 effort = registry.assignedEffort();
    const i64 capacity = registry.totalCapacity();
    const i64 utilization = capacity == 0 ? 0 : effort * 10000 / capacity;
    vector<i64> skills;
    vector<i64> loads;
    vector<i64> efforts;
    for (Employee *employee : registry.orderedEmployees()) {
        skills.push_back(employee->skill);
        loads.push_back(employee->load);
    }
    for (Task *task : registry.orderedTasks()) {
        efforts.push_back(task->effort);
    }
    return {
        "REPORT employees=" + to_string(counts.employees) + " tasks=" +
            to_string(counts.tasks) + " open=" + to_string(counts.open) +
            " active=" + to_string(counts.active) + " complete=" +
            to_string(counts.complete),
        "UTIL bps=" + to_string(utilization),
        "SKILL_MEAN x100=" + to_string(meanX100(skills)),
        "LOAD_MEDIAN x100=" + to_string(medianX100(loads)),
        "EFFORT_P90 x100=" + to_string(percentileX100(efforts, 90)),
        "OUTLIERS count=" + to_string(countOutliers(loads)),
    };
}

}  // namespace engine
