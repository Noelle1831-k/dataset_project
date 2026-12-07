#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr int kScoreCap = 10000;
constexpr int kMaxPoints = 32;
constexpr i64 kValueMin = 0;
constexpr i64 kValueMax = 1000000;
}  // namespace

Dataset engine::build_dataset(const string &ident, const string &name,
                              const vector<i64> &values, int sensitivity) {
    if (ident.empty() || name.empty()) throw DomainError("BAD_ARG");
    if (values.size() < 1 || static_cast<int>(values.size()) > kMaxPoints) {
        throw DomainError("BAD_ARG");
    }
    for (i64 value : values) {
        if (value < kValueMin || value > kValueMax) throw DomainError("BAD_ARG");
    }
    if (sensitivity < 1 || sensitivity > 100) throw DomainError("BAD_ARG");
    Dataset dataset;
    dataset.ident = ident;
    dataset.name = name;
    dataset.values = values;
    dataset.sensitivity = sensitivity;
    return dataset;
}

Dataset engine::clone_dataset(const Dataset &dataset) {
    Dataset copy = dataset;
    copy.values = dataset.values;
    return copy;
}

int engine::threshold_for(int sensitivity) {
    return kScoreCap / sensitivity;
}

string engine::classify(int score, int sensitivity) {
    return score >= threshold_for(sensitivity) ? "ANOMALOUS" : "NORMAL";
}
