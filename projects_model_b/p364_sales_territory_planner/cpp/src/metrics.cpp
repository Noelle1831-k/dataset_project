#include "common.hpp"
using namespace std;
using namespace engine;

Report engine::computeReport(const vector<Territory> &entities, size_t historyDepth) {
    Report report;
    vector<i64> scores;
    report.count = static_cast<i64>(entities.size());
    report.history = static_cast<i64>(historyDepth);
    for (const Territory &entity : entities) {
        report.quota += entity.quota;
        report.revenue += entity.revenue;
        report.customers += entity.customers;
        const i64 score = territoryScore(entity);
        scores.push_back(score);
        if (score < 4000) ++report.low;
    }
    if (report.quota > 0) {
        report.attainment = min((report.revenue * 10000LL) / report.quota, 10000LL);
    }
    sort(scores.begin(), scores.end());
    if (report.count > 0) {
        i64 totalScore = 0;
        for (i64 score : scores) totalScore += score;
        report.mean = totalScore / report.count;
        const size_t count = scores.size();
        if (count % 2 == 1) {
            report.median = scores[count / 2];
        } else {
            report.median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
        }
        report.p90 = scores[((count - 1) * 90) / 100];
    }
    return report;
}

string engine::formatReport(const Report &report) {
    ostringstream out;
    out << "OK REPORT N=" << report.count
        << " QUOTA=" << report.quota
        << " REVENUE=" << report.revenue
        << " CUSTOMERS=" << report.customers
        << " ATTAINMENT_BPS=" << report.attainment
        << " MEAN_SCORE=" << report.mean
        << " MEDIAN_SCORE=" << report.median
        << " P90_SCORE=" << report.p90
        << " LOW_COVERAGE=" << report.low
        << " HISTORY=" << report.history;
    return out.str();
}
