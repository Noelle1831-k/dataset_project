#include "app.hpp"

using namespace std;

long long Clip::end() const {
    return start + duration;
}

int Store::count() const {
    return static_cast<int>(clips.size());
}

int Store::find_index(const string &cid) const {
    for (int index = 0; index < count(); ++index) {
        if (clips[index].cid == cid) {
            return index;
        }
    }
    return -1;
}

Clip *Store::find(const string &cid) {
    int index = find_index(cid);
    return index < 0 ? nullptr : &clips[index];
}

const Clip *Store::find(const string &cid) const {
    int index = find_index(cid);
    return index < 0 ? nullptr : &clips[index];
}

bool Store::insert(const Clip &clip) {
    if (count() >= MAX_CLIPS) {
        return false;
    }
    clips.push_back(clip);
    return true;
}

bool Store::remove_at(int index) {
    if (index < 0 || index >= count()) {
        return false;
    }
    clips.erase(clips.begin() + index);
    return true;
}

Store Store::clone() const {
    Store fresh;
    fresh.clips = clips;
    return fresh;
}

void Store::replace_with(const Store &other) {
    clips = other.clips;
}
