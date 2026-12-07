#include "common.hpp"

namespace engine {

namespace {

i64 average(const std::vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 median(const std::vector<i64> &values) {
    if (values.empty()) return 0;
    std::vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

std::string adviceCode(i64 pct) {
    if (pct < 2500) return "START_SMALL";
    if (pct < 5000) return "BUILD_ROUTINE";
    if (pct < 7500) return "SEEK_FEEDBACK";
    return "SHARE_EXPERIENCE";
}

}  // namespace

std::vector<std::string> renderReport(const Registry &registry, const std::string &uid) {
    const User &user = registry.at(uid);
    i64 total = totalPoints(user);
    i64 goalTotal = totalGoal(user);
    i64 totalPct = skillPct(total, goalTotal);
    std::vector<std::string> lines;
    lines.push_back("USER " + user.uid + " " + user.name + " focus=" + user.focus +
                    " level=" + levelFor(total));
    for (const auto &skill : skills()) {
        i64 pct = skillPct(user.points.at(skill), user.goals.at(skill));
        lines.push_back("SKILL " + skill + " pts=" + std::to_string(user.points.at(skill)) +
                        " goal=" + std::to_string(user.goals.at(skill)) +
                        " pct=" + std::to_string(pct));
    }
    lines.push_back("TOTAL pts=" + std::to_string(total) + " goal=" +
                    std::to_string(goalTotal) + " pct=" + std::to_string(totalPct));
    WeakSkill weak = weakestSkill(user);
    i64 gap = std::max<i64>(0, user.goals.at(weak.skill) - user.points.at(weak.skill));
    lines.push_back("FOCUS " + weak.skill + " gap=" + std::to_string(gap) +
                    " pct=" + std::to_string(weak.pct));
    lines.push_back("ADVICE " + weak.skill + " " + adviceCode(weak.pct));
    std::vector<i64> totals;
    for (const User *member : registry.allUsers()) totals.push_back(totalPoints(*member));
    lines.push_back("COMMUNITY members=" + std::to_string(totals.size()) +
                    " mean=" + std::to_string(average(totals)) +
                    " median=" + std::to_string(median(totals)));
    return lines;
}

}  // namespace engine
