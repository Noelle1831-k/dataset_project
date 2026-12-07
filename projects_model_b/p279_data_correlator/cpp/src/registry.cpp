#include "common.hpp"

using namespace std;
using namespace engine;

i64 Repository::count() const {
    return static_cast<i64>(items_.size());
}

bool Repository::contains(const string &ident) const {
    for (const Series &series : items_) {
        if (series.ident == ident) {
            return true;
        }
    }
    return false;
}

Series *Repository::find(const string &ident) {
    for (Series &series : items_) {
        if (series.ident == ident) {
            return &series;
        }
    }
    return nullptr;
}

const Series *Repository::find(const string &ident) const {
    for (const Series &series : items_) {
        if (series.ident == ident) {
            return &series;
        }
    }
    return nullptr;
}

void Repository::add(const Series &series) {
    items_.push_back(series);
    revision_ += 1;
}

void Repository::remove(const string &ident) {
    for (auto iterator = items_.begin(); iterator != items_.end(); ++iterator) {
        if (iterator->ident == ident) {
            items_.erase(iterator);
            revision_ += 1;
            return;
        }
    }
}

void Repository::commit() {
    revision_ += 1;
}

vector<Series> Repository::all() const {
    vector<Series> result;
    result.reserve(items_.size());
    for (const Series &series : items_) {
        result.push_back(cloneSeries(series));
    }
    return result;
}

vector<string> Repository::ids() const {
    vector<string> result;
    for (const Series &series : items_) {
        result.push_back(series.ident);
    }
    return result;
}

Snapshot Repository::snapshot() const {
    Snapshot payload;
    payload.revision = revision_;
    payload.items = snapshotPayload(items_);
    return payload;
}

void Repository::restore(const Snapshot &payload) {
    items_.clear();
    for (const Series &series : payload.items) {
        items_.push_back(cloneSeries(series));
    }
    revision_ = payload.revision;
}

i64 Repository::revision() const {
    return revision_;
}
