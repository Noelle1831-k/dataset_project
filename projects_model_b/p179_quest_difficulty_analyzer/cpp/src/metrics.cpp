#include "common.hpp"

using namespace std;

namespace engine {

Summary summarize(const Registry &registry) {
    Summary summary;
    const vector<Quest> quests = registry.quests();
    vector<i64> scores;
    scores.reserve(quests.size());
    for (const Quest &quest : quests) {
        scores.push_back(quest.score());
    }
    sort(scores.begin(), scores.end());
    summary.count = static_cast<i64>(scores.size());
    i64 total = 0;
    for (i64 value : scores) {
        total += value;
    }
    summary.average = summary.count == 0 ? 0 : total / summary.count;
    summary.minimum = summary.count == 0 ? 0 : scores.front();
    summary.maximum = summary.count == 0 ? 0 : scores.back();
    if (summary.count > 0) {
        const i64 rank = max<i64>(1, (9 * summary.count + 9) / 10);
        summary.p90 = scores[static_cast<size_t>(
            min<i64>(summary.count - 1, rank - 1))];
        if (summary.count % 2 == 0) {
            const i64 middle = summary.count / 2;
            summary.median = (scores[static_cast<size_t>(middle - 1)] +
                              scores[static_cast<size_t>(middle)]) / 2;
        } else {
            summary.median = scores[static_cast<size_t>(summary.count / 2)];
        }
    }
    for (i64 value : scores) {
        if (value >= 4500) summary.alerts += 1;
        if (value > summary.average * 2) summary.outliers += 1;
    }
    summary.tiers = registry.tierCounts();
    return summary;
}

string formatReport(const Summary &summary) {
    ostringstream out;
    out << "REPORT total=" << summary.count << " avg=" << summary.average
        << " min=" << summary.minimum << " max=" << summary.maximum
        << " median=" << summary.median << " p90=" << summary.p90
        << " alerts=" << summary.alerts << " outliers=" << summary.outliers
        << " tiers=";
    for (size_t index = 0; index < TIERS.size(); ++index) {
        if (index > 0) out << ",";
        out << TIERS[index] << ":" << summary.tiers[index];
    }
    return out.str();
}

}  // namespace engine
