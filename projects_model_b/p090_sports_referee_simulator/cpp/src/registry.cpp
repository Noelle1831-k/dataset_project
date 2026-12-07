#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::bind(Match &match) {
    order_ = match.ids();
    teams_.clear();
    for (size_t i = 0; i < order_.size(); ++i) {
        map<string, Team>::iterator it = match.teams.find(order_[i]);
        if (it != match.teams.end()) {
            teams_[order_[i]] = &it->second;
        }
    }
}

void Registry::reset() {
    order_.clear();
    teams_.clear();
}

bool Registry::has(const string &ident) const {
    return teams_.find(ident) != teams_.end();
}

Team *Registry::lookup(const string &ident) {
    map<string, Team *>::iterator it = teams_.find(ident);
    if (it == teams_.end()) {
        return NULL;
    }
    return it->second;
}

const Team *Registry::lookup(const string &ident) const {
    map<string, Team *>::const_iterator it = teams_.find(ident);
    if (it == teams_.end()) {
        return NULL;
    }
    return it->second;
}

const vector<string> &Registry::ids() const {
    return order_;
}

vector<i64> Registry::discipline_values() const {
    vector<i64> values;
    for (size_t i = 0; i < order_.size(); ++i) {
        map<string, Team *>::const_iterator it = teams_.find(order_[i]);
        if (it != teams_.end()) {
            values.push_back(it->second->discipline);
        }
    }
    sort(values.begin(), values.end());
    return values;
}

string Registry::top() const {
    if (order_.empty()) {
        return string();
    }
    string best = order_[0];
    i64 bestScore = 0;
    for (size_t i = 0; i < order_.size(); ++i) {
        const Team *team = lookup(order_[i]);
        if (team == NULL) {
            continue;
        }
        if (i == 0) {
            best = order_[i];
            bestScore = team->discipline;
            continue;
        }
        if (team->discipline > bestScore ||
            (team->discipline == bestScore && order_[i] < best)) {
            best = order_[i];
            bestScore = team->discipline;
        }
    }
    return best;
}

i64 Registry::saturated() const {
    i64 count = 0;
    for (size_t i = 0; i < order_.size(); ++i) {
        const Team *team = lookup(order_[i]);
        if (team != NULL && team->discipline >= kDiscMax) {
            count += 1;
        }
    }
    return count;
}
