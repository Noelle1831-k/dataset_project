#include "common.hpp"

using namespace std;
using namespace engine;

static Result failure(const string &code) {
    Result result;
    result.error = code;
    return result;
}

Snapshot Engine::capture() const {
    Snapshot snapshot;
    snapshot.samples = registry_.snapshot();
    snapshot.model = model_;
    snapshot.trained = has_model_;
    return snapshot;
}

void Engine::checkpoint() {
    journal_.record(capture());
}

Result Engine::register_sample(const Sample &sample) {
    if (registry_.get(sample.ident) != nullptr) {
        return failure("EXISTS");
    }
    checkpoint();
    registry_.add(sample);
    has_model_ = false;
    Result result;
    result.ok = true;
    result.kind = "REGISTER";
    result.id = sample.ident;
    result.label = sample.label;
    result.total = registry_.count();
    return result;
}

Result Engine::update_sample(const Sample &sample) {
    if (registry_.get(sample.ident) == nullptr) {
        return failure("NOT_FOUND");
    }
    checkpoint();
    registry_.update(sample);
    has_model_ = false;
    Result result;
    result.ok = true;
    result.kind = "UPDATE";
    result.id = sample.ident;
    result.label = sample.label;
    result.total = registry_.count();
    return result;
}

Result Engine::remove_sample(const string &ident) {
    if (registry_.get(ident) == nullptr) {
        return failure("NOT_FOUND");
    }
    checkpoint();
    registry_.remove(ident);
    has_model_ = false;
    Result result;
    result.ok = true;
    result.kind = "REMOVE";
    result.id = ident;
    result.total = registry_.count();
    return result;
}

Result Engine::train() {
    vector<Sample> samples = registry_.all_samples();
    if (samples.empty()) {
        return failure("NO_DATA");
    }
    model_ = rebuild_model(samples);
    has_model_ = true;
    Result result;
    result.ok = true;
    result.kind = "TRAIN";
    result.classes = static_cast<int>(model_.size());
    result.samples = static_cast<int>(samples.size());
    result.accuracy_bps = static_cast<int>(accuracy_bps(samples, model_));
    return result;
}

Result Engine::predict(i64 x, i64 y) {
    if (!has_model_) {
        return failure("NO_MODEL");
    }
    pair<string, i64> hit = nearest_centroid(model_, x, y);
    Result result;
    result.ok = true;
    result.kind = "PREDICT";
    result.label = hit.first;
    result.distance = hit.second;
    result.centroids = static_cast<int>(model_.size());
    return result;
}

Result Engine::leaderboard(int limit, int min_count) {
    if (!has_model_) {
        return failure("NO_MODEL");
    }
    Result result;
    result.ok = true;
    result.kind = "LEADERBOARD";
    result.rows = rank_classes(registry_.all_samples(), model_, limit, min_count);
    return result;
}

Result Engine::rollback(int steps) {
    Snapshot snapshot;
    int restored = journal_.restore(steps, snapshot);
    if (restored <= 0) {
        return failure("NO_HISTORY");
    }
    registry_.restore(snapshot.samples);
    model_ = snapshot.model;
    has_model_ = snapshot.trained;
    Result result;
    result.ok = true;
    result.kind = "ROLLBACK";
    result.restored = restored;
    result.total = registry_.count();
    result.trained = has_model_;
    return result;
}
