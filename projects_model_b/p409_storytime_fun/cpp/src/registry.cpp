#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::contains(const string& story_id) const {
    return items_.find(story_id) != items_.end();
}

Story* Registry::find(const string& story_id) {
    auto it = items_.find(story_id);
    return it == items_.end() ? nullptr : &it->second;
}

const Story* Registry::find(const string& story_id) const {
    auto it = items_.find(story_id);
    return it == items_.end() ? nullptr : &it->second;
}

void Registry::add(const Story& story) {
    items_[story.story_id] = story;
}

bool Registry::remove(const string& story_id, Story& removed) {
    auto it = items_.find(story_id);
    if (it == items_.end()) return false;
    removed = it->second;
    items_.erase(it);
    return true;
}

void Registry::restore(const Story& story) {
    items_[story.story_id] = story;
}

i64 Registry::active_count() const {
    return static_cast<i64>(items_.size());
}

vector<Story> Registry::all_stories() const {
    vector<Story> result;
    result.reserve(items_.size());
    for (const auto& entry : items_) result.push_back(entry.second);
    return result;
}
