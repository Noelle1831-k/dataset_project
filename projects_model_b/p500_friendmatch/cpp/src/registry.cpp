#include "common.hpp"
using namespace std;
namespace engine {
bool Registry::add(const Profile& profile) {
    return profiles_.emplace(profile.pid, profile).second;
}
Profile* Registry::find(const string& pid) {
    auto it = profiles_.find(pid);
    return it == profiles_.end() ? nullptr : &it->second;
}
const Profile* Registry::find(const string& pid) const {
    auto it = profiles_.find(pid);
    return it == profiles_.end() ? nullptr : &it->second;
}
bool Registry::copy_profile(const string& pid, Profile& out) const {
    auto it = profiles_.find(pid);
    if (it == profiles_.end()) return false;
    out = it->second;
    return true;
}
void Registry::replace(const Profile& profile) { profiles_[profile.pid] = profile; }
bool Registry::remove(const string& pid) { return profiles_.erase(pid) > 0; }
vector<Profile> Registry::all_active() const {
    vector<Profile> values;
    for (const auto& item : profiles_) {
        if (item.second.status == "ACTIVE") values.push_back(item.second);
    }
    return values;
}
int Registry::count() const { return static_cast<int>(profiles_.size()); }
int Registry::active_count() const { return static_cast<int>(all_active().size()); }
int Registry::distinct_cities() const {
    set<string> cities;
    for (const Profile& profile : all_active()) cities.insert(profile.city);
    return static_cast<int>(cities.size());
}
}
