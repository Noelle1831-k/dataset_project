#include "app.hpp"

using namespace std;

vector<Source> rankedSources(Store &store) {
    vector<Source> rows = gatherSources(store, "", false);
    sort(rows.begin(), rows.end(), [](const Source &left, const Source &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        return left.id < right.id;
    });
    return rows;
}

vector<string> topLines(Store &store, const string &countText) {
    vector<string> lines;
    long long count = 0;
    if (!parseInteger(countText, count) || count <= 0 || count > MAX_TOP) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<Source> rows = rankedSources(store);
    if (rows.empty()) {
        lines.push_back("NONE");
        return lines;
    }
    long long limit = count;
    if (limit > static_cast<long long>(rows.size())) {
        limit = static_cast<long long>(rows.size());
    }
    for (long long i = 0; i < limit; i += 1) {
        const Source &source = rows[static_cast<size_t>(i)];
        lines.push_back(to_string(i + 1) + " " + source.id + " " + to_string(source.total));
    }
    return lines;
}

bool bestSource(Store &store, Source &out) {
    vector<Source> rows = rankedSources(store);
    if (rows.empty()) {
        return false;
    }
    out = rows[0];
    return true;
}
