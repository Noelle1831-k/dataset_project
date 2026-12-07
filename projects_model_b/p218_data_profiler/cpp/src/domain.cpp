#include "common.hpp"

using namespace std;
using namespace engine;

Dataset Dataset::clone() const {
    return Dataset{ident, name, group, values};
}

string engine::statusCode(Status status) {
    switch (status) {
    case Status::Ok: return "OK";
    case Status::BadArg: return "BAD_ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    case Status::Limit: return "LIMIT";
    case Status::Exists: return "EXISTS";
    case Status::NoHistory: return "NO_HISTORY";
    default: return "UNKNOWN_CMD";
    }
}

Dataset engine::buildDataset(const string &ident, const string &name, const string &group) {
    Dataset dataset;
    dataset.ident = ident;
    dataset.name = name;
    dataset.group = group.empty() ? DEFAULT_GROUP : group;
    return dataset;
}

Status engine::applyAppend(Dataset &dataset, optional<i64> value) {
    if (static_cast<i64>(dataset.values.size()) >= MAX_SAMPLES) {
        return Status::Limit;
    }
    dataset.values.push_back(value);
    return Status::Ok;
}

Status engine::applyReplace(Dataset &dataset, i64 index, optional<i64> value) {
    if (index < 1 || index > static_cast<i64>(dataset.values.size())) {
        return Status::NotFound;
    }
    dataset.values[static_cast<size_t>(index - 1)] = value;
    return Status::Ok;
}

vector<i64> engine::presentValues(const Dataset &dataset) {
    vector<i64> values;
    for (const optional<i64> &value : dataset.values) {
        if (value.has_value()) {
            values.push_back(*value);
        }
    }
    return values;
}

bool engine::metricIsValid(const string &metric) {
    return metric == "mean" || metric == "median" || metric == "missing"
        || metric == "range" || metric == "outliers";
}
