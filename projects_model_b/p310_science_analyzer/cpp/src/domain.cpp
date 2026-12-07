#include "common.hpp"

namespace engine {

using namespace std;

Sample dom_make_sample(const string &id, const string &group, i64 value, i64 weight) {
    if (value < VALUE_MIN || value > VALUE_MAX) fail(Status::BadArg);
    if (weight < WEIGHT_MIN || weight > WEIGHT_MAX) fail(Status::BadArg);
    Sample sample{id, group, value, weight};
    if (!dom_valid_sample(sample)) fail(Status::BadArg);
    return sample;
}

bool dom_valid_sample(const Sample &sample) {
    return !sample.id.empty() && sample.id.size() <= 32 && !sample.group.empty() &&
           sample.group.size() <= 24 && sample.value >= VALUE_MIN &&
           sample.value <= VALUE_MAX && sample.weight >= WEIGHT_MIN &&
           sample.weight <= WEIGHT_MAX;
}

Sample dom_changed_sample(const Sample &source, i64 value, i64 weight) {
    return dom_make_sample(source.id, source.group, value, weight);
}

i64 dom_metric_value(const Sample &sample, const string &metric) {
    if (metric == "score") return sample.score();
    if (metric == "value") return sample.value;
    if (metric == "weight") return sample.weight;
    fail(Status::BadArg);
}

}  // namespace engine
