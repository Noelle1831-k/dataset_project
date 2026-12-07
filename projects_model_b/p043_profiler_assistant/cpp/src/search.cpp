#include "common.hpp"

namespace engine {
using namespace std;

namespace {

string render_row(const Profile &profile) {
    ostringstream out;
    out << "ROW id=" << profile.id << " cpu=" << profile.cpu
        << " mem=" << profile.mem << " io=" << profile.io
        << " calls=" << profile.calls;
    return out.str();
}

}  // namespace

vector<string> search_filter(const Registry &registry, const Request &request) {
    vector<Profile> matches;
    for (const Profile &profile : registry_sorted(registry)) {
        i64 value = profile_metric(profile, request.field);
        if (value >= request.minv && value <= request.maxv) matches.push_back(profile);
    }
    if (request.sort == "id") {
        sort(matches.begin(), matches.end(), [](const Profile &left, const Profile &right) {
            return left.id < right.id;
        });
    } else {
        const string field = request.sort;
        sort(matches.begin(), matches.end(), [&field](const Profile &left, const Profile &right) {
            i64 difference = profile_metric(left, field) - profile_metric(right, field);
            if (difference != 0) return difference < 0;
            return left.id < right.id;
        });
    }
    size_t total = matches.size();
    size_t shown = request.top > 0
        ? min(total, static_cast<size_t>(request.top)) : total;
    vector<string> lines{"OK FILTER count=" + to_string(total) +
                         " shown=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) lines.push_back(render_row(matches[index]));
    return lines;
}

vector<string> search_leaderboard(const Registry &registry, const Request &request) {
    vector<pair<i64, Profile>> scored;
    for (const Profile &profile : registry_sorted(registry)) {
        scored.emplace_back(profile_metric(profile, request.metric), profile);
    }
    sort(scored.begin(), scored.end(), [](const pair<i64, Profile> &left,
                                          const pair<i64, Profile> &right) {
        if (left.first != right.first) return left.first > right.first;
        return left.second.id < right.second.id;
    });
    size_t shown = min(scored.size(), static_cast<size_t>(request.top));
    vector<string> lines{"OK LEADERBOARD count=" + to_string(scored.size()) +
                         " shown=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        ostringstream out;
        out << "RANK " << (index + 1) << " id=" << scored[index].second.id
            << " score=" << scored[index].first;
        lines.push_back(out.str());
    }
    return lines;
}

}  // namespace engine
