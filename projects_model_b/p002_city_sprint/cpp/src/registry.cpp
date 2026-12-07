#include "common.hpp"

using namespace std;
using namespace engine;

void Repository::add(const Racer &racer) {
    if (get(racer.id) != nullptr) throw OperationError("DUPLICATE");
    items_.push_back(racer);
}

Racer *Repository::get(const string &id) {
    for (Racer &racer : items_) {
        if (racer.id == id) return &racer;
    }
    return nullptr;
}

vector<Racer> Repository::all() const {
    vector<Racer> rows = items_;
    sort(rows.begin(), rows.end(), [](const Racer &left, const Racer &right) {
        return left.id < right.id;
    });
    return rows;
}

int Repository::size() const {
    return static_cast<int>(items_.size());
}

vector<Racer> Repository::snapshot() const {
    return items_;
}

void Repository::restore(const vector<Racer> &snapshot) {
    items_ = snapshot;
}

map<RacerStatus, int> Repository::statusCounts() const {
    map<RacerStatus, int> counts;
    counts[RacerStatus::Ready] = 0;
    counts[RacerStatus::Raced] = 0;
    counts[RacerStatus::Penalty] = 0;
    counts[RacerStatus::Banned] = 0;
    for (const Racer &racer : items_) counts[racer.status] += 1;
    return counts;
}
