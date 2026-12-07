#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::percentile90(const vector<i64>& scores) {
    if (scores.empty()) return 0;
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    i64 index = (9 * static_cast<i64>(ordered.size()) + 9) / 10 - 1;
    if (index < 0) index = 0;
    return ordered[static_cast<size_t>(index)];
}

vector<string> engine::renderReport(const vector<Entry>& source, int vaultCount, i64 top) {
    i64 total = 0, count = static_cast<i64>(source.size());
    vector<i64> scores;
    i64 strong = 0, good = 0, fair = 0, weak = 0, critical = 0;
    for (const Entry& entry : source) {
        total += entry.strength;
        scores.push_back(entry.strength);
        if (entry.grade == "STRONG") ++strong;
        else if (entry.grade == "GOOD") ++good;
        else if (entry.grade == "FAIR") ++fair;
        else if (entry.grade == "WEAK") ++weak;
        else ++critical;
    }
    i64 mean = count ? total / count : 0;
    i64 median = 0;
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    if (count == 1) median = ordered[0];
    else if (count > 1) {
        if (count % 2 == 1) median = ordered[static_cast<size_t>(count / 2)];
        else median = (ordered[static_cast<size_t>(count / 2 - 1)]
                     + ordered[static_cast<size_t>(count / 2)]) / 2;
    }
    ostringstream out;
    out << "REPORT total=" << count << " vaults=" << vaultCount
        << " mean=" << mean << " median=" << median
        << " p90=" << percentile90(scores) << " strong=" << strong
        << " good=" << good << " fair=" << fair << " weak=" << weak
        << " critical=" << critical;
    vector<string> lines{out.str()};
    vector<Entry> ranked = topEntries(source, top);
    if (ranked.empty()) {
        lines.push_back("TOP NONE");
    } else {
        for (const Entry& entry : ranked) {
            lines.push_back("TOP id=" + entry.ident + " strength="
                + to_string(entry.strength) + " grade=" + entry.grade);
        }
    }
    return lines;
}
