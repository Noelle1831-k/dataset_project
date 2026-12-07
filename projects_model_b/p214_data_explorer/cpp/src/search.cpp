#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::compare_value(i64 value, const string &op, i64 threshold) {
    if (op == "LT") {
        return value < threshold;
    }
    if (op == "LE") {
        return value <= threshold;
    }
    if (op == "EQ") {
        return value == threshold;
    }
    if (op == "NE") {
        return value != threshold;
    }
    if (op == "GE") {
        return value >= threshold;
    }
    return value > threshold;
}

bool engine::observation_less(const Observation &left, const Observation &right) {
    if (left.value != right.value) {
        return left.value < right.value;
    }
    return left.key < right.key;
}

vector<Observation> engine::filter_observations(Dataset &dataset, const string &op,
                                                i64 threshold, const string *tag) {
    vector<Observation> matches;
    for (auto &entry : dataset.rows) {
        const Observation &observation = entry.second;
        if (tag != nullptr && observation.tag != *tag) {
            continue;
        }
        if (compare_value(observation.value, op, threshold)) {
            matches.push_back(observation);
        }
    }
    sort(matches.begin(), matches.end(), observation_less);
    return matches;
}

vector<Observation> engine::top_values(Dataset &dataset, size_t limit) {
    vector<Observation> ordered;
    for (auto &entry : dataset.rows) {
        ordered.push_back(entry.second);
    }
    sort(ordered.begin(), ordered.end(), [](const Observation &left, const Observation &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.key < right.key;
    });
    if (ordered.size() > limit) {
        ordered.resize(limit);
    }
    return ordered;
}
