#include "app.hpp"

using namespace std;

void Store::clear() {
    skills_.clear();
}

bool Store::has(int id) const {
    return skills_.find(id) != skills_.end();
}

bool Store::get(int id, Skill &out) const {
    map<int, Skill>::const_iterator found = skills_.find(id);
    if (found == skills_.end()) {
        return false;
    }
    out = found->second;
    return true;
}

bool Store::insert(const Skill &record) {
    if (static_cast<int>(skills_.size()) >= MAX_SKILLS) {
        return false;
    }
    if (skills_.find(record.id) != skills_.end()) {
        return false;
    }
    skills_[record.id] = record;
    return true;
}

bool Store::replace(const Skill &record) {
    map<int, Skill>::iterator found = skills_.find(record.id);
    if (found == skills_.end()) {
        return false;
    }
    found->second = record;
    return true;
}

bool Store::remove(int id, Skill &out) {
    map<int, Skill>::iterator found = skills_.find(id);
    if (found == skills_.end()) {
        return false;
    }
    out = found->second;
    skills_.erase(found);
    return true;
}

void Store::values(vector<Skill> &out) const {
    out.clear();
    for (map<int, Skill>::const_iterator it = skills_.begin(); it != skills_.end(); ++it) {
        out.push_back(it->second);
    }
}

int Store::size() const {
    return static_cast<int>(skills_.size());
}
