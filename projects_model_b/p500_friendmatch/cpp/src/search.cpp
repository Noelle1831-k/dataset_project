#include "common.hpp"
using namespace std;
namespace engine {
vector<MatchRow> rank_matches(const Registry& registry, const string& pid, int limit) {
    vector<MatchRow> rows;
    const Profile* subject = registry.find(pid);
    if (subject == nullptr) return rows;
    for (const Profile& other : registry.all_active()) {
        if (other.pid == pid) continue;
        pair<int, int> result = compatibility(*subject, other);
        MatchRow row;
        row.score = result.first;
        row.shared = result.second;
        row.pid = other.pid;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const MatchRow& left, const MatchRow& right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.shared != right.shared) return left.shared > right.shared;
        return left.pid < right.pid;
    });
    if (static_cast<int>(rows.size()) > limit) rows.resize(static_cast<std::size_t>(limit));
    return rows;
}
vector<Profile> filter_profiles(const Registry& registry, int low, int high,
                                const string& city, const string& interest) {
    vector<Profile> selected;
    for (const Profile& profile : registry.all_active()) {
        if (profile.age < low || profile.age > high) continue;
        if (!city.empty() && profile.city != city) continue;
        if (!interest.empty() && find(profile.interests.begin(), profile.interests.end(), interest) == profile.interests.end())
            continue;
        selected.push_back(profile);
    }
    sort(selected.begin(), selected.end(), [](const Profile& left, const Profile& right) {
        if (left.age != right.age) return left.age < right.age;
        return left.pid < right.pid;
    });
    return selected;
}
vector<pair<string, int>> top_interest_counts(const Registry& registry, int limit) {
    map<string, int> counts;
    for (const Profile& profile : registry.all_active()) {
        for (const string& interest : profile.interests) counts[interest] += 1;
    }
    vector<pair<string, int>> rows(counts.begin(), counts.end());
    sort(rows.begin(), rows.end(), [](const pair<string, int>& left, const pair<string, int>& right) {
        if (left.second != right.second) return left.second > right.second;
        return left.first < right.first;
    });
    if (static_cast<int>(rows.size()) > limit) rows.resize(static_cast<std::size_t>(limit));
    return rows;
}
}
