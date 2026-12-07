#include "common.hpp"

using namespace std;
using namespace engine;

Feed *Registry::find(const string &cam) {
    auto it = feeds_.find(cam);
    return it == feeds_.end() ? nullptr : &it->second;
}

const Feed *Registry::find(const string &cam) const {
    auto it = feeds_.find(cam);
    return it == feeds_.end() ? nullptr : &it->second;
}

bool Registry::insert(const Feed &feed) {
    return feeds_.emplace(feed.cam, feed).second;
}

bool Registry::drop(const string &cam) {
    return feeds_.erase(cam) > 0;
}

void Registry::reset() {
    feeds_.clear();
}

vector<const Feed *> Registry::ordered() const {
    vector<const Feed *> rows;
    for (const auto &pair : feeds_) {
        rows.push_back(&pair.second);
    }
    return rows;
}

size_t Registry::size() const {
    return feeds_.size();
}

vector<i64> Registry::totals() const {
    i64 count = 0;
    i64 dwell = 0;
    i64 motion = 0;
    for (const auto &pair : feeds_) {
        count += pair.second.count;
        dwell += pair.second.dwell;
        motion += pair.second.motion;
    }
    return {count, dwell, motion};
}
