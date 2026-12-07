#include "common.hpp"
using namespace std;
namespace engine {
Stats compute_stats(const Registry& registry) {
    Stats stats;
    vector<Profile> active = registry.all_active();
    vector<int> ages;
    for (const Profile& profile : active) ages.push_back(profile.age);
    sort(ages.begin(), ages.end());
    int total = 0;
    for (int age : ages) total += age;
    stats.profiles = registry.count();
    stats.active = static_cast<int>(active.size());
    stats.mean_age = ages.empty() ? 0 : total / static_cast<int>(ages.size());
    stats.median_age = ages.empty() ? 0 : ages[(ages.size() - 1) / 2];
    stats.cities = registry.distinct_cities();
    stats.top_interests = top_interest_counts(registry, 3);
    return stats;
}
vector<string> render_matches(const vector<MatchRow>& rows) {
    vector<string> lines{"MATCH " + to_string(rows.size())};
    for (std::size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " " + rows[index].pid + " " +
                        to_string(rows[index].score) + " " + to_string(rows[index].shared));
    }
    return lines;
}
vector<string> render_filter(const vector<Profile>& profiles) {
    vector<string> lines{"FILTER " + to_string(profiles.size())};
    for (const Profile& profile : profiles) {
        lines.push_back("PROFILE " + profile.pid + " " + to_string(profile.age) + " " +
                        profile.city + " " + to_string(profile.interests.size()));
    }
    return lines;
}
vector<string> render_report(const Stats& stats) {
    string leaders;
    for (std::size_t index = 0; index < stats.top_interests.size(); ++index) {
        if (index > 0) leaders += ",";
        leaders += stats.top_interests[index].first + ":" + to_string(stats.top_interests[index].second);
    }
    if (leaders.empty()) leaders = "NONE";
    return {"PROFILES " + to_string(stats.profiles), "ACTIVE " + to_string(stats.active),
            "MEAN_AGE " + to_string(stats.mean_age), "MEDIAN_AGE " + to_string(stats.median_age),
            "CITIES " + to_string(stats.cities), "TOP_INTERESTS " + leaders};
}
}
