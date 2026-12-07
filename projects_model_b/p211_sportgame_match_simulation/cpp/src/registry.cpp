#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Match& match) {
    if (matches_.find(match.mid) != matches_.end()) {
        return false;
    }
    matches_[match.mid] = match;
    created_ += 1;
    return true;
}

Match* Registry::get(const string& mid) {
    auto found = matches_.find(mid);
    return found == matches_.end() ? nullptr : &found->second;
}

const Match* Registry::get(const string& mid) const {
    auto found = matches_.find(mid);
    return found == matches_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& mid) const {
    return matches_.find(mid) != matches_.end();
}

bool Registry::remove(const string& mid) {
    auto found = matches_.find(mid);
    if (found == matches_.end()) {
        return false;
    }
    matches_.erase(found);
    removed_ += 1;
    return true;
}

size_t Registry::size() const {
    return matches_.size();
}

vector<const Match*> Registry::ordered() const {
    vector<const Match*> result;
    result.reserve(matches_.size());
    for (const auto& entry : matches_) {
        result.push_back(&entry.second);
    }
    return result;
}

string Registry::counter_line() const {
    ostringstream out;
    out << "REGISTRY active=" << matches_.size()
        << " created=" << created_
        << " removed=" << removed_;
    return out.str();
}

}  // namespace engine
