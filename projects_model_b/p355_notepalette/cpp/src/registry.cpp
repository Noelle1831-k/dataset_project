#include "common.hpp"

namespace engine {
using namespace std;

void Registry::add(const Palette& palette) {
    palettes_[palette.pid] = palette;
}

Palette* Registry::get(const string& pid) {
    auto found = palettes_.find(pid);
    return found == palettes_.end() ? nullptr : &found->second;
}

const Palette* Registry::get(const string& pid) const {
    auto found = palettes_.find(pid);
    return found == palettes_.end() ? nullptr : &found->second;
}

bool Registry::has(const string& pid) const {
    return palettes_.count(pid) != 0;
}

void Registry::remove(const string& pid) {
    palettes_.erase(pid);
}

vector<Palette*> Registry::values() {
    vector<Palette*> result;
    for (auto& entry : palettes_) result.push_back(&entry.second);
    return result;
}

vector<const Palette*> Registry::values() const {
    vector<const Palette*> result;
    for (const auto& entry : palettes_) result.push_back(&entry.second);
    return result;
}

vector<string> Registry::ids() const {
    vector<string> result;
    for (const auto& entry : palettes_) result.push_back(entry.first);
    sort(result.begin(), result.end());
    return result;
}

size_t Registry::size() const {
    return palettes_.size();
}

i64 Registry::total_colors() const {
    i64 total = 0;
    for (const auto& entry : palettes_) total += static_cast<i64>(entry.second.colors.size());
    return total;
}
}
