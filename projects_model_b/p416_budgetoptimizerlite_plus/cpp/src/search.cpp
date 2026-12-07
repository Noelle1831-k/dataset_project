#include "common.hpp"
using namespace std;
using namespace engine;

struct Candidate {
    const Plan *plan;
    i64 value;
};

vector<string> engine::rankLines(const Repository &repository, const Fields &fields) {
    requireFields(fields, {"metric"}, {"limit", "order", "min", "max"});
    string metric = decodeEnum(fields, "metric", {"remaining", "expenses", "savings", "utilization"});
    i64 limitValue = decodeIntDefault(fields, "limit", 1, 100, 5);
    string order = fields.find("order") == fields.end()
                       ? "desc"
                       : decodeEnum(fields, "order", {"asc", "desc"});
    optional<i64> minimum;
    optional<i64> maximum;
    if (fields.find("min") != fields.end()) minimum = decodeInt(fields, "min");
    if (fields.find("max") != fields.end()) maximum = decodeInt(fields, "max");
    if (minimum && maximum && *minimum > *maximum) {
        throw EngineError(Status::BadArg, "rank range");
    }
    vector<Candidate> candidates;
    for (const Plan *plan : repository.allPlans()) {
        i64 value = metricValue(*plan, metric);
        if (minimum && value < *minimum) continue;
        if (maximum && value > *maximum) continue;
        candidates.push_back(Candidate{plan, value});
    }
    sort(candidates.begin(), candidates.end(), [&order](const Candidate &left, const Candidate &right) {
        if (left.value != right.value) {
            return order == "desc" ? left.value > right.value : left.value < right.value;
        }
        return left.plan->id < right.plan->id;
    });
    size_t selectedCount = min(candidates.size(), static_cast<size_t>(limitValue));
    vector<string> lines{"RANK count=" + to_string(selectedCount) + " metric=" + metric +
                         " limit=" + to_string(limitValue)};
    for (size_t index = 0; index < selectedCount; ++index) {
        const Candidate &candidate = candidates[index];
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + candidate.plan->id +
                        " metric=" + metric + " value=" + to_string(candidate.value));
    }
    return lines;
}
