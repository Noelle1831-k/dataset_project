#include "common.hpp"

using namespace std;

namespace engine {

size_t Registry::count() const { return rows_.size(); }

bool Registry::contains(const string &oid) const {
    return rows_.find(oid) != rows_.end();
}

const Observation &Registry::require(const string &oid) const {
    map<string, Observation>::const_iterator it = rows_.find(oid);
    if (it == rows_.end()) {
        throw CliError("NO_ID");
    }
    return it->second;
}

void Registry::add(const Observation &observation) {
    if (rows_.find(observation.id) != rows_.end()) {
        throw CliError("DUP_ID");
    }
    if (static_cast<int>(rows_.size()) >= MAX_OBS) {
        throw CliError("CAP");
    }
    rows_.insert(make_pair(observation.id, observation));
}

void Registry::remove(const string &oid) {
    require(oid);
    rows_.erase(oid);
}

int Registry::patch(const string &oid, const map<string, i64> &changes) {
    map<string, Observation>::iterator it = rows_.find(oid);
    if (it == rows_.end()) {
        throw CliError("NO_ID");
    }
    int changed = 0;
    for (map<string, i64>::const_iterator change = changes.begin();
         change != changes.end(); ++change) {
        map<string, i64>::iterator current =
            it->second.values.find(change->first);
        if (current == it->second.values.end() || current->second != change->second) {
            changed += 1;
        }
        it->second.values[change->first] = change->second;
    }
    return changed;
}

vector<string> Registry::ids() const {
    vector<string> names;
    for (map<string, Observation>::const_iterator it = rows_.begin();
         it != rows_.end(); ++it) {
        names.push_back(it->first);
    }
    return names;
}

vector<Observation> Registry::rows() const {
    vector<Observation> result;
    for (map<string, Observation>::const_iterator it = rows_.begin();
         it != rows_.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

vector<string> Registry::variables() const {
    vector<string> names;
    for (map<string, Observation>::const_iterator it = rows_.begin();
         it != rows_.end(); ++it) {
        for (map<string, i64>::const_iterator value = it->second.values.begin();
             value != it->second.values.end(); ++value) {
            names.push_back(value->first);
        }
    }
    sort(names.begin(), names.end());
    names.erase(unique(names.begin(), names.end()), names.end());
    return names;
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    for (map<string, Observation>::const_iterator it = rows_.begin();
         it != rows_.end(); ++it) {
        copy[it->first] = it->second.values;
    }
    return copy;
}

void Registry::restore(const Snapshot &snapshot) {
    rows_.clear();
    for (Snapshot::const_iterator it = snapshot.begin(); it != snapshot.end();
         ++it) {
        Observation observation;
        observation.id = it->first;
        observation.values = it->second;
        rows_.insert(make_pair(it->first, observation));
    }
}

}  // namespace engine
