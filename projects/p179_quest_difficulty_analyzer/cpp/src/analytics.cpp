#include "app.hpp"

std::string statsLine(const Roster &roster) {
    std::vector<Quest> rows = rosterSnapshot(roster);
    int count = static_cast<int>(rows.size());
    if (count == 0) {
        return "STATS count=0 total=0 avg=0 min=0 max=0 S=0 A=0 B=0 C=0 D=0";
    }
    int total = 0;
    int low = 1000000000;
    int high = -1;
    std::map<std::string, int> counts;
    for (int i = 0; i < count; ++i) {
        int score = questScore(rows[i]);
        total += score;
        if (score < low) {
            low = score;
        }
        if (score > high) {
            high = score;
        }
        counts[questGrade(score)] += 1;
    }
    int average = total / count;
    std::ostringstream out;
    out << "STATS count=" << count << " total=" << total << " avg=" << average
        << " min=" << low << " max=" << high
        << " S=" << counts["S"] << " A=" << counts["A"]
        << " B=" << counts["B"] << " C=" << counts["C"]
        << " D=" << counts["D"];
    return out.str();
}
