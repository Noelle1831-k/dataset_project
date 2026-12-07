#include "common.hpp"

namespace engine {
using namespace std;

namespace {
const i64 kAlertThreshold = 500000;
}  // namespace

i64 profile_total(const Profile &profile) {
    return profile.cpu + profile.mem + profile.io;
}

i64 profile_hotspot(const Profile &profile) {
    return 4 * profile.cpu + 2 * profile.mem + profile.io + 3 * profile.calls;
}

i64 profile_metric(const Profile &profile, const string &name) {
    if (name == "total") return profile_total(profile);
    if (name == "cpu") return profile.cpu;
    if (name == "mem") return profile.mem;
    if (name == "io") return profile.io;
    return profile.calls;
}

Profile make_profile(const Request &request) {
    Profile profile;
    profile.id = request.id;
    profile.cpu = request.cpu;
    profile.mem = request.mem;
    profile.io = request.io;
    profile.calls = request.calls;
    return profile;
}

Profile profile_with_metric(const Profile &profile, const string &name, i64 value) {
    Profile changed = profile;
    if (name == "cpu") changed.cpu = value;
    if (name == "mem") changed.mem = value;
    if (name == "io") changed.io = value;
    if (name == "calls") changed.calls = value;
    return changed;
}

string alert_line(const Profile &profile) {
    if (profile_hotspot(profile) < kAlertThreshold) return "";
    ostringstream out;
    out << "ALERT id=" << profile.id << " hotspot=" << profile_hotspot(profile);
    return out.str();
}

}  // namespace engine
