#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::reportLines(const Registry &registry, i64 tick) {
    Totals totals = registry.totals();
    i64 average = totals.cards > 0 ? totals.score / totals.cards : 0;
    vector<string> lines;
    ostringstream header;
    header << "REPORT cards=" << totals.cards << " units=" << totals.units
           << " value=" << totals.value << " score=" << totals.score
           << " avg=" << average << " tick=" << tick;
    lines.push_back(header.str());
    map<string, i64> counts = registry.conditionCounts();
    ostringstream bucket;
    bucket << "CONDS";
    for (const string &name : conditionNames()) {
        auto found = counts.find(name);
        bucket << " " << name << "=" << (found == counts.end() ? 0 : found->second);
    }
    lines.push_back(bucket.str());
    vector<Card> ranked = registry.allCards();
    sort(ranked.begin(), ranked.end(), [](const Card &left, const Card &right) {
        i64 a = left.score();
        i64 b = right.score();
        if (a != b) return a > b;
        return left.id < right.id;
    });
    size_t size = min<size_t>(3, ranked.size());
    lines.push_back("LEADER count=" + to_string(size));
    for (size_t index = 0; index < size; ++index) {
        lines.push_back("LEADER " + to_string(index + 1) + " id=" + ranked[index].id +
                        " score=" + to_string(ranked[index].score()));
    }
    return lines;
}
