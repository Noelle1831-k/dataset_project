#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::commit(const Snapshot &snap, const string &op,
                                       const string &ds_id, vector<string> lines) {
    registry_.mark_mutation();
    journal_.record(snap, op, ds_id);
    return lines;
}

vector<string> OperationEngine::reg_register(const string &ds_id,
                                             const string &label) {
    if (registry_.has(ds_id)) {
        return {kErrDupId};
    }
    if (registry_.size() >= kMaxDatasets) {
        return {kErrLimit};
    }
    Snapshot snap = registry_.snapshot();
    registry_.create(ds_id, label);
    return commit(snap, "REGISTER", ds_id, {met_register(ds_id, label)});
}

vector<string> OperationEngine::reg_add(const string &ds_id, i64 value) {
    Dataset *dataset = registry_.find_mut(ds_id);
    if (dataset == nullptr) {
        return {kErrNoId};
    }
    if (dataset->values.size() >= kMaxObservations) {
        return {kErrLimit};
    }
    Snapshot snap = registry_.snapshot();
    if (!registry_.add_value(*dataset, value)) {
        return {kErrLimit};
    }
    return commit(snap, "ADD", ds_id, {met_add(ds_id, value, dataset->count())});
}

vector<string> OperationEngine::reg_freq(const string &ds_id) {
    const Dataset *dataset = registry_.find(ds_id);
    if (dataset == nullptr) {
        return {kErrNoId};
    }
    return met_freq(*dataset, srch_frequency(*dataset));
}

vector<string> OperationEngine::reg_leaderboard(const string &ds_id, size_t limit) {
    const Dataset *dataset = registry_.find(ds_id);
    if (dataset == nullptr) {
        return {kErrNoId};
    }
    if (dataset->values.empty()) {
        return {kErrEmpty};
    }
    return met_leaderboard(*dataset, srch_leaderboard(*dataset, limit), limit);
}

vector<string> OperationEngine::reg_stats(const string &ds_id) {
    const Dataset *dataset = registry_.find(ds_id);
    if (dataset == nullptr) {
        return {kErrNoId};
    }
    if (dataset->values.empty()) {
        return {kErrEmpty};
    }
    return {met_stats(*dataset, met_compute(*dataset))};
}

vector<string> OperationEngine::reg_filter(const string &ds_id, i64 low, i64 high) {
    if (low > high) {
        return {kErrRange};
    }
    const Dataset *dataset = registry_.find(ds_id);
    if (dataset == nullptr) {
        return {kErrNoId};
    }
    if (dataset->values.empty()) {
        return {kErrEmpty};
    }
    return {met_filter(*dataset, low, high, srch_range(*dataset, low, high))};
}

vector<string> OperationEngine::reg_inspect(const string &ds_id) {
    const Dataset *dataset = registry_.find(ds_id);
    if (dataset == nullptr) {
        return {kErrNoId};
    }
    return {met_inspect(*dataset, registry_.revision(), journal_.depth(),
                        journal_.last_op())};
}

vector<string> OperationEngine::reg_rollback(size_t count) {
    const size_t undone = journal_.undo(count, registry_);
    return {met_rollback(undone, registry_.revision())};
}
