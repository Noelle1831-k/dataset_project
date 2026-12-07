#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Scale& scale) {
    if (scale.sid.empty() || scales.count(scale.sid) != 0) {
        return false;
    }
    scales.emplace(scale.sid, scale);
    ++insertions;
    return true;
}

Scale* Registry::get(const string& sid) {
    auto it = scales.find(sid);
    return it == scales.end() ? nullptr : &it->second;
}

const Scale* Registry::get(const string& sid) const {
    auto it = scales.find(sid);
    return it == scales.end() ? nullptr : &it->second;
}

bool Registry::has(const string& sid) const {
    return scales.count(sid) != 0;
}

vector<const Scale*> Registry::values() const {
    vector<const Scale*> result;
    result.reserve(scales.size());
    for (const auto& entry : scales) {
        result.push_back(&entry.second);
    }
    return result;
}

size_t Registry::count() const {
    return scales.size();
}

int Registry::pitch_total() const {
    int total = 0;
    for (const auto& entry : scales) {
        total += static_cast<int>(entry.second.pitches.size());
    }
    return total;
}

string Registry::busiest_id() const {
    string bestId;
    int bestCount = -1;
    for (const auto& entry : scales) {
        int count = static_cast<int>(entry.second.pitches.size());
        if (count > bestCount) {
            bestId = entry.first;
            bestCount = count;
        }
    }
    return bestId;
}
