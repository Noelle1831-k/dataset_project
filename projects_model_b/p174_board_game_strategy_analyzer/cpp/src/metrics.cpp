#include "common.hpp"
using namespace std;
namespace engine {
i64 percentile(const vector<Strategy>& items, i64 numerator, i64 denominator) {
    if (items.empty() || denominator <= 0) return 0;
    vector<i64> rates;
    for (const Strategy& item : items) rates.push_back(item.rate);
    sort(rates.begin(), rates.end());
    size_t index = static_cast<size_t>(((rates.size() - 1) * numerator) / denominator);
    return rates[index];
}
Summary evaluateMetrics(const vector<Strategy>& items) {
    Summary summary;
    summary.count = static_cast<i64>(items.size());
    vector<i64> rates;
    for (const Strategy& item : items) {
        summary.games += item.games;
        summary.wins += item.wins;
        rates.push_back(item.rate);
    }
    sort(rates.begin(), rates.end());
    i64 total = 0;
    for (i64 value : rates) total += value;
    summary.avg = summary.count == 0 ? 0 : total / summary.count;
    summary.median = rates[(rates.size() - 1) / 2];
    summary.best = rates.back();
    summary.worst = rates.front();
    return summary;
}
string reportLine(const vector<Strategy>& items) {
    Summary s = evaluateMetrics(items);
    ostringstream out;
    out << "OK REPORT count=" << s.count << " games=" << s.games << " wins=" << s.wins
        << " avg=" << s.avg << " median=" << s.median << " best=" << s.best
        << " worst=" << s.worst;
    return out.str();
}
}
