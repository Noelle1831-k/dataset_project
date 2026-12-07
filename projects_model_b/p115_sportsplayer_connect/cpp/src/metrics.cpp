#include "common.hpp"
using namespace std;
using namespace engine;

static i64 median_value(const vector<i64>& values) {
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 percentile(const vector<i64>& values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    size_t index = (values.size() * static_cast<size_t>(percent)) / 100;
    if (index >= values.size()) {
        index = values.size() - 1;
    }
    return values[index];
}

vector<string> engine::render_stats(const Registry& registry) {
    vector<Athlete> athletes = registry.all();
    vector<string> lines;
    ostringstream head;
    head << "STATS athletes=" << athletes.size() << " sports="
         << registry.sports_count() << " matches=" << registry.total_matches();
    lines.push_back(head.str());
    if (athletes.empty()) {
        lines.push_back("METRIC avg_skill_bp=0 median_skill=0 p90_skill=0 outliers=0");
        lines.push_back("LEADER id=0 matches=0 skill=0");
        return lines;
    }
    vector<i64> skills;
    i64 total = 0;
    for (const Athlete& athlete : athletes) {
        skills.push_back(athlete.skill);
        total += athlete.skill;
    }
    sort(skills.begin(), skills.end());
    i64 average_bp = (total * 100) / static_cast<i64>(skills.size());
    i64 median = median_value(skills);
    i64 p90 = percentile(skills, 90);
    i64 outliers = 0;
    for (i64 value : skills) {
        if (std::abs(value - median) >= 3) {
            outliers += 1;
        }
    }
    ostringstream metric;
    metric << "METRIC avg_skill_bp=" << average_bp << " median_skill=" << median
           << " p90_skill=" << p90 << " outliers=" << outliers;
    lines.push_back(metric.str());
    sort(athletes.begin(), athletes.end(), [](const Athlete& a, const Athlete& b) {
        if (a.matches != b.matches) return a.matches > b.matches;
        if (a.skill != b.skill) return a.skill > b.skill;
        return a.id < b.id;
    });
    ostringstream leader;
    leader << "LEADER id=" << athletes[0].id << " matches=" << athletes[0].matches
           << " skill=" << athletes[0].skill;
    lines.push_back(leader.str());
    map<string, int> by_sport;
    for (const Athlete& athlete : athletes) {
        by_sport[athlete.sport] += 1;
    }
    for (const auto& entry : by_sport) {
        lines.push_back("SPORT " + entry.first + " " + to_string(entry.second));
    }
    return lines;
}
