#include "common.hpp"

using namespace std;
using namespace engine;

Entity *Registry::find(const string &ident) {
    const auto found = index_.find(ident);
    return found == index_.end() ? nullptr : &found->second;
}

const Entity *Registry::find(const string &ident) const {
    const auto found = index_.find(ident);
    return found == index_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string &ident) const {
    return index_.count(ident) != 0;
}

void Registry::add(const Entity &source) {
    Entity stored = source;
    stored.seq = nextSeq_;
    nextSeq_ += 1;
    index_[stored.ident] = stored;
}

bool Registry::replace(const Entity &entity) {
    const auto found = index_.find(entity.ident);
    if (found == index_.end()) {
        return false;
    }
    found->second = entity;
    return true;
}

bool Registry::remove(const string &ident) {
    return index_.erase(ident) != 0;
}

size_t Registry::count() const {
    return index_.size();
}

vector<Entity> Registry::entities() const {
    vector<Entity> result;
    result.reserve(index_.size());
    for (const auto &entry : index_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Entity &left, const Entity &right) {
        if (left.seq != right.seq) {
            return left.seq < right.seq;
        }
        return left.ident < right.ident;
    });
    return result;
}

int Registry::childCount(const string &ident) const {
    int total = 0;
    for (const auto &entry : index_) {
        if (entry.second.parent == ident) {
            total += 1;
        }
    }
    return total;
}

bool Registry::isDescendant(const string &candidate, const string &ancestor) const {
    string cursor = candidate;
    int seen = 0;
    while (cursor != "-") {
        if (cursor == ancestor) {
            return true;
        }
        const auto found = index_.find(cursor);
        if (found == index_.end()) {
            return false;
        }
        cursor = found->second.parent;
        seen += 1;
        if (seen > static_cast<int>(index_.size()) + 1) {
            return true;
        }
    }
    return false;
}
