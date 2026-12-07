#include "common.hpp"
using namespace std;
using namespace engine;

bool Repository::add(Plan plan) {
    return plans_.emplace(plan.id, std::move(plan)).second;
}

Plan *Repository::get(const string &id) {
    auto found = plans_.find(id);
    return found == plans_.end() ? nullptr : &found->second;
}

const Plan *Repository::get(const string &id) const {
    auto found = plans_.find(id);
    return found == plans_.end() ? nullptr : &found->second;
}

bool Repository::remove(const string &id) {
    return plans_.erase(id) > 0;
}

vector<const Plan *> Repository::allPlans() const {
    vector<const Plan *> result;
    result.reserve(plans_.size());
    for (const auto &item : plans_) result.push_back(&item.second);
    sort(result.begin(), result.end(), [](const Plan *left, const Plan *right) {
        return left->id < right->id;
    });
    return result;
}

size_t Repository::count() const {
    return plans_.size();
}

i64 Repository::recordCount() const {
    i64 total = 0;
    for (const auto &item : plans_) total += static_cast<i64>(item.second.records.size());
    return total;
}

i64 Repository::takeSequence() {
    i64 current = nextSeq_;
    nextSeq_ += 1;
    return current;
}

Repository Repository::snapshot() const {
    return *this;
}

void Repository::restore(const Repository &state) {
    plans_ = state.plans_;
    nextSeq_ = state.nextSeq_;
}
