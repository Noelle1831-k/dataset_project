#include "common.hpp"

using namespace std;

namespace engine {

Stats describe(const vector<i64> &values) {
    Stats stats;
    i64 count = static_cast<i64>(values.size());
    i64 total = 0;
    for (size_t index = 0; index < values.size(); ++index) {
        total += values[index];
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    stats.n = count;
    stats.meanMu = truncDiv(total * 1000, count);
    if (count % 2 == 1) {
        stats.medianMu = ordered[static_cast<size_t>((count - 1) / 2)] * 1000;
    } else {
        i64 low = ordered[static_cast<size_t>(count / 2 - 1)];
        i64 high = ordered[static_cast<size_t>(count / 2)];
        stats.medianMu = truncDiv((low + high) * 1000, 2);
    }
    stats.lowest = ordered[0];
    stats.highest = ordered[static_cast<size_t>(count - 1)];
    stats.spread = stats.highest - stats.lowest;
    return stats;
}

string formatCorrelate(const CorrResult &entry) {
    ostringstream line;
    line << "OK CORRELATE a=" << entry.a << " b=" << entry.b
         << " n=" << entry.n << " r_bp=" << entry.rBp << " dir=" << entry.dir
         << " class=" << entry.klass;
    return line.str();
}

string formatReport(const string &varName, const Stats &stats) {
    ostringstream line;
    line << "OK REPORT var=" << varName << " n=" << stats.n
         << " mean_mu=" << stats.meanMu << " median_mu=" << stats.medianMu
         << " min=" << stats.lowest << " max=" << stats.highest
         << " spread=" << stats.spread;
    return line.str();
}

string formatPair(int position, const CorrResult &entry) {
    ostringstream line;
    line << "PAIR rank=" << position << " a=" << entry.a << " b=" << entry.b
         << " r_bp=" << entry.rBp << " n=" << entry.n
         << " class=" << entry.klass;
    return line.str();
}

string formatError(const string &code) { return "ERR " + code; }

}  // namespace engine
