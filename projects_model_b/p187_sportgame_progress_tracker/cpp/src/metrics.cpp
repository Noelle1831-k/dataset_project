#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

EngineError metricsError(Status status, const string &code) {
    return {status, code};
}

} // namespace

ReportStats MetricsCalculator::calculate(const map<string, Performance> &records) const {
    vector<Performance> ordered = orderedRecords(records);
    if (ordered.empty()) {
        throw metricsError(Status::Empty, "EMPTY");
    }
    vector<i64> scores;
    scores.reserve(ordered.size());
    i64 total = 0;
    i64 minutes = 0;
    for (const Performance &record : ordered) {
        scores.push_back(record.score);
        total += record.score;
        minutes += record.minutes;
    }
    const i64 count = static_cast<i64>(scores.size());
    vector<i64> sorted = scores;
    sort(sorted.begin(), sorted.end());
    ReportStats stats;
    stats.games = count;
    stats.total = total;
    stats.mean = total / count;
    if (count % 2 == 0) {
        stats.median = (sorted[static_cast<size_t>(count / 2 - 1)]
                        + sorted[static_cast<size_t>(count / 2)]) / 2;
    } else {
        stats.median = sorted[static_cast<size_t>(count / 2)];
    }
    stats.best = sorted.back();
    stats.worst = sorted.front();
    stats.spread = stats.best - stats.worst;
    stats.consistency = 10000 - stats.spread * 10;
    stats.minutes = minutes;
    stats.delta = ordered.back().score - ordered.front().score;
    for (i64 score : scores) {
        if (score * 5 < stats.mean * 4) {
            ++stats.outliers;
        }
    }
    return stats;
}

string MetricsCalculator::formatReport(const Athlete &athlete, const ReportStats &stats) const {
    ostringstream stream;
    stream << "REPORT athlete=" << athlete.athleteId << " sport=" << athlete.sport
           << " games=" << stats.games << " total=" << stats.total
           << " mean=" << stats.mean << " median=" << stats.median
           << " best=" << stats.best << " worst=" << stats.worst
           << " spread=" << stats.spread << " consistency=" << stats.consistency
           << " minutes=" << stats.minutes << " delta=" << stats.delta
           << " outliers=" << stats.outliers;
    return stream.str();
}

vector<string> MetricsCalculator::formatRank(const string &sport,
                                              const RankingResult &result) const {
    vector<string> lines;
    ostringstream header;
    header << "RANK sport=" << sport << " count=" << result.total;
    lines.push_back(header.str());
    for (size_t index = 0; index < result.rows.size(); ++index) {
        const RankRow &row = result.rows[index];
        ostringstream stream;
        stream << "RANK pos=" << index + 1 << " athlete=" << row.athlete
               << " best=" << row.best << " total=" << row.total
               << " games=" << row.games;
        lines.push_back(stream.str());
    }
    return lines;
}
