#include "common.hpp"
using namespace std;
namespace engine {

vector<string> renderQuoteLines(const vector<Quote> &batch) {
    vector<string> lines;
    if (batch.empty()) return lines;
    lines.push_back("BEST provider=" + batch[0].provider +
                    " fare=" + to_string(batch[0].fare));
    for (size_t i = 0; i < batch.size(); ++i) {
        string line = "RANK " + to_string(i + 1) + " provider=" + batch[i].provider;
        line += " mode=" + batch[i].mode + " fare=" + to_string(batch[i].fare);
        lines.push_back(line);
    }
    return lines;
}

string renderRollback(size_t undone, size_t remaining) {
    return "OK rolled_back=" + to_string(undone) + " remaining=" + to_string(remaining);
}

vector<string> renderFilter(const vector<const Quote *> &rows) {
    if (rows.empty()) return {"EMPTY"};
    vector<string> lines;
    lines.push_back("MATCH " + to_string(rows.size()));
    for (const Quote *quote : rows) {
        string line = "QUOTE route=" + quote->route + " provider=" + quote->provider;
        line += " mode=" + quote->mode + " fare=" + to_string(quote->fare);
        lines.push_back(line);
    }
    return lines;
}

vector<string> renderLeaderboard(const vector<Row> &rows) {
    if (rows.empty()) return {"EMPTY"};
    vector<string> lines;
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back("RANK " + to_string(i + 1) + " provider=" + rows[i].ident +
                        " wins=" + to_string(rows[i].wins));
    }
    return lines;
}

vector<string> renderReport(const Stats &stats, size_t providerCount) {
    if (stats.count == 0) {
        return {"EMPTY", "PROVIDERS " + to_string(providerCount)};
    }
    return {
        "COUNT " + to_string(stats.count),
        "MIN " + to_string(stats.min),
        "MAX " + to_string(stats.max),
        "MEAN " + to_string(stats.mean),
        "MEDIAN " + to_string(stats.median),
        "P90 " + to_string(stats.p90),
        "ROUTES " + to_string(stats.routes),
        "PROVIDERS " + to_string(providerCount),
    };
}
}  // namespace engine
