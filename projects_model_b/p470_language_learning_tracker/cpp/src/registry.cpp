#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Learner &learner) {
    if (rows_.find(learner.learner_id) != rows_.end()) {
        return false;
    }
    rows_[learner.learner_id] = learner;
    return true;
}

Learner *Registry::get(const string &learner_id) {
    auto found = rows_.find(learner_id);
    return found == rows_.end() ? nullptr : &found->second;
}

const Learner *Registry::get(const string &learner_id) const {
    auto found = rows_.find(learner_id);
    return found == rows_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string &learner_id) const {
    return rows_.find(learner_id) != rows_.end();
}

bool Registry::remove(const string &learner_id) {
    return rows_.erase(learner_id) > 0;
}

void Registry::replace(const Learner &learner) {
    rows_[learner.learner_id] = learner;
}

vector<const Learner *> Registry::values() const {
    vector<const Learner *> result;
    for (const auto &pair : rows_) {
        result.push_back(&pair.second);
    }
    return result;
}

size_t Registry::size() const {
    return rows_.size();
}
