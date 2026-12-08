#include "common.hpp"
using namespace std;
using namespace engine;

Status VideoRegistry::add(const Video& video) {
    const auto found = by_id_.find(video.vid);
    if (found != by_id_.end()) return Status::Empty;
    by_id_[video.vid] = video;
    mutations_ += 1;
    return Status::Ok;
}

Video* VideoRegistry::get(const string& vid) {
    const auto found = by_id_.find(vid);
    return found == by_id_.end() ? nullptr : &found->second;
}

const Video* VideoRegistry::get(const string& vid) const {
    const auto found = by_id_.find(vid);
    return found == by_id_.end() ? nullptr : &found->second;
}

bool VideoRegistry::remove(const string& vid) {
    const auto found = by_id_.find(vid);
    if (found == by_id_.end()) return false;
    by_id_.erase(found);
    mutations_ += 1;
    return true;
}

vector<Video*> VideoRegistry::videos() {
    vector<Video*> result;
    for (auto& item : by_id_) result.push_back(&item.second);
    return result;
}

vector<const Video*> VideoRegistry::const_videos() const {
    vector<const Video*> result;
    for (const auto& item : by_id_) result.push_back(&item.second);
    return result;
}

vector<string> VideoRegistry::ids() const {
    vector<string> result;
    for (const auto& item : by_id_) result.push_back(item.first);
    return result;
}

size_t VideoRegistry::count() const {
    return by_id_.size();
}

i64 VideoRegistry::cue_count() const {
    i64 total = 0;
    for (const auto& item : by_id_) {
        total += static_cast<i64>(item.second.cues.size());
    }
    return total;
}
