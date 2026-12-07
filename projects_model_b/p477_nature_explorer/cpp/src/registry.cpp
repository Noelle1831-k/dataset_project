#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 Registry::speciesCount() const {
    return speciesTotal_;
}

const Species *Registry::getSpecies(const string &sid) const {
    auto it = species_.find(sid);
    return it == species_.end() ? nullptr : &it->second;
}

bool Registry::addSpecies(const Species &entry) {
    if (speciesTotal_ >= MAX_SPECIES || species_.count(entry.sid) > 0) {
        return false;
    }
    species_.emplace(entry.sid, entry);
    bySpecies_[entry.sid] = vector<string>();
    ++speciesTotal_;
    return true;
}

bool Registry::dropSpecies(const string &sid) {
    auto it = species_.find(sid);
    if (it == species_.end()) {
        return false;
    }
    species_.erase(it);
    bySpecies_.erase(sid);
    --speciesTotal_;
    return true;
}

const Observation *Registry::getObservation(const string &oid) const {
    auto it = observations_.find(oid);
    return it == observations_.end() ? nullptr : &it->second;
}

bool Registry::addObservation(const Observation &entry) {
    if (obsTotal_ >= MAX_OBS || observations_.count(entry.oid) > 0) {
        return false;
    }
    if (species_.count(entry.sid) == 0) {
        return false;
    }
    observations_.emplace(entry.oid, entry);
    bySpecies_[entry.sid].push_back(entry.oid);
    ++obsTotal_;
    return true;
}

bool Registry::dropObservation(const string &oid) {
    auto it = observations_.find(oid);
    if (it == observations_.end()) {
        return false;
    }
    Observation saved = it->second;
    auto bucket = bySpecies_.find(saved.sid);
    if (bucket != bySpecies_.end()) {
        auto &ids = bucket->second;
        ids.erase(std::remove(ids.begin(), ids.end(), oid), ids.end());
    }
    observations_.erase(it);
    --obsTotal_;
    return true;
}

bool Registry::replaceObservation(const Observation &entry) {
    if (!dropObservation(entry.oid)) {
        return false;
    }
    return addObservation(entry);
}

vector<Observation> Registry::observationsFor(const string &sid) const {
    vector<Observation> result;
    auto bucket = bySpecies_.find(sid);
    if (bucket == bySpecies_.end()) {
        return result;
    }
    for (const string &oid : bucket->second) {
        auto it = observations_.find(oid);
        if (it != observations_.end()) {
            result.push_back(it->second);
        }
    }
    return result;
}

vector<Observation> Registry::allObservations() const {
    vector<Observation> result;
    result.reserve(observations_.size());
    for (const auto &pair : observations_) {
        result.push_back(pair.second);
    }
    return result;
}

vector<string> Registry::speciesIds() const {
    vector<string> ids;
    ids.reserve(species_.size());
    for (const auto &pair : species_) {
        ids.push_back(pair.first);
    }
    return ids;
}

}  // namespace engine
