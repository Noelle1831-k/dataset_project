#include "common.hpp"

namespace engine {
using namespace std;

Registry::Registry() : next_seq_(0) {}

void Registry::add_athlete(const Athlete &athlete) {
    athletes_[athlete.id] = athlete;
}

const Athlete *Registry::get_athlete(const string &athlete_id) const {
    map<string, Athlete>::const_iterator it = athletes_.find(athlete_id);
    if (it == athletes_.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::has_athlete(const string &athlete_id) const {
    return athletes_.find(athlete_id) != athletes_.end();
}

void Registry::add_shot(const Shot &shot) {
    const i64 seq = next_seq_;
    shots_[seq] = shot;
    index_[shot.shot_id] = seq;
    ++next_seq_;
}

const Shot *Registry::get_shot(i64 shot_id) const {
    unordered_map<i64, i64>::const_iterator idx = index_.find(shot_id);
    if (idx == index_.end()) {
        return nullptr;
    }
    map<i64, Shot>::const_iterator it = shots_.find(idx->second);
    if (it == shots_.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::remove_shot(i64 shot_id, Shot &out) {
    unordered_map<i64, i64>::iterator idx = index_.find(shot_id);
    if (idx == index_.end()) {
        return false;
    }
    const i64 seq = idx->second;
    map<i64, Shot>::iterator it = shots_.find(seq);
    if (it == shots_.end()) {
        return false;
    }
    out = it->second;
    shots_.erase(it);
    index_.erase(idx);
    return true;
}

Status Registry::replace_shot(const Shot &shot) {
    unordered_map<i64, i64>::const_iterator idx = index_.find(shot.shot_id);
    if (idx == index_.end()) {
        return Status::NoShot;
    }
    shots_[idx->second] = shot;
    return Status::Ok;
}

vector<Shot> Registry::shots_for(const string &athlete_id) const {
    vector<Shot> found;
    for (map<i64, Shot>::const_iterator it = shots_.begin(); it != shots_.end(); ++it) {
        if (it->second.athlete_id == athlete_id) {
            found.push_back(it->second);
        }
    }
    return found;
}

vector<Athlete> Registry::all_athletes() const {
    vector<Athlete> found;
    for (map<string, Athlete>::const_iterator it = athletes_.begin(); it != athletes_.end(); ++it) {
        found.push_back(it->second);
    }
    return found;
}

vector<Shot> Registry::all_shots() const {
    vector<Shot> found;
    for (map<i64, Shot>::const_iterator it = shots_.begin(); it != shots_.end(); ++it) {
        found.push_back(it->second);
    }
    return found;
}

Registry::Snapshot Registry::snapshot() const {
    Snapshot state;
    state.athletes = athletes_;
    state.shots = shots_;
    state.index = index_;
    return state;
}

void Registry::load(const Snapshot &state) {
    athletes_ = state.athletes;
    shots_ = state.shots;
    index_ = state.index;
}

i64 Registry::count_athletes() const {
    return static_cast<i64>(athletes_.size());
}

i64 Registry::count_shots() const {
    return static_cast<i64>(shots_.size());
}

}  // namespace engine
