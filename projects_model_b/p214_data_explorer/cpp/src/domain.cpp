#include "common.hpp"

using namespace std;
using namespace engine;

Observation *Dataset::get(const string &key) {
    auto found = rows.find(key);
    if (found == rows.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Dataset::put(const Observation &observation) {
    if (rows.find(observation.key) == rows.end() && rows.size() >= MAX_ROWS) {
        return false;
    }
    rows[observation.key] = observation;
    return true;
}

bool Dataset::discard(const string &key, Observation &removed) {
    auto found = rows.find(key);
    if (found == rows.end()) {
        return false;
    }
    removed = found->second;
    rows.erase(found);
    return true;
}

size_t Dataset::count() const {
    return rows.size();
}

Dataset engine::build_dataset(const string &dataset_id, const string &name) {
    Dataset dataset;
    dataset.dataset_id = dataset_id;
    dataset.name = name;
    return dataset;
}

Observation engine::build_observation(const string &key, i64 value, const string &tag) {
    Observation observation;
    observation.key = key;
    observation.value = value;
    observation.tag = tag;
    return observation;
}

bool engine::is_filter_op(const string &op) {
    return op == "LT" || op == "LE" || op == "EQ" ||
           op == "NE" || op == "GE" || op == "GT";
}

bool engine::alert_for(i64 value) {
    i64 magnitude = value < 0 ? -value : value;
    return magnitude >= ALERT_MAGNITUDE;
}
