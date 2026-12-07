#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Clip& clip) {
    if (clips_.find(clip.id) != clips_.end()) {
        return false;
    }
    clips_.emplace(clip.id, clip);
    order_.push_back(clip.id);
    counters_["adds"] += 1;
    return true;
}

Clip* Registry::find(const std::string& id) {
    unordered_map<string, Clip>::iterator it = clips_.find(id);
    return it == clips_.end() ? nullptr : &it->second;
}

const Clip* Registry::find(const std::string& id) const {
    unordered_map<string, Clip>::const_iterator it = clips_.find(id);
    return it == clips_.end() ? nullptr : &it->second;
}

bool Registry::remove(const std::string& id) {
    unordered_map<string, Clip>::iterator it = clips_.find(id);
    if (it == clips_.end()) {
        return false;
    }
    clips_.erase(it);
    for (vector<string>::iterator walk = order_.begin(); walk != order_.end(); ++walk) {
        if (*walk == id) {
            order_.erase(walk);
            break;
        }
    }
    counters_["deletes"] += 1;
    return true;
}

std::size_t Registry::size() const {
    return clips_.size();
}

std::vector<std::string> Registry::ids() const {
    return order_;
}

i64 Registry::totalMarks() const {
    i64 total = 0;
    for (unordered_map<string, Clip>::const_iterator it = clips_.begin(); it != clips_.end(); ++it) {
        total += it->second.markCount;
    }
    return total;
}

void Registry::note(const std::string& event) {
    map<string, i64>::iterator it = counters_.find(event);
    if (it != counters_.end()) {
        it->second += 1;
    }
}

const std::map<std::string, i64>& Registry::counters() const {
    return counters_;
}

}  // namespace engine
