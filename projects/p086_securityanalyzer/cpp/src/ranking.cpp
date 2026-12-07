#include "app.hpp"

using namespace std;

long long assetScore(Store &store, const Asset &asset) {
    long long raw = 0;
    vector<Vuln *> rows = assetFindings(store, asset.aid, true);
    for (size_t i = 0; i < rows.size(); i += 1) {
        Vuln *vuln = rows[i];
        raw += static_cast<long long>(vuln->severity) * vuln->scoreBp * asset.tier;
    }
    return raw / 1000;
}

vector<pair<string, long long> > scoreRows(Store &store) {
    vector<pair<string, long long> > rows;
    vector<string> ids = store.assetIds();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Asset *asset = store.asset(ids[i]);
        rows.push_back(make_pair(ids[i], assetScore(store, *asset)));
    }
    return rows;
}

bool rankOrder(const pair<string, long long> &left, const pair<string, long long> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

vector<string> rankAssets(Store &store, int k) {
    vector<pair<string, long long> > rows = scoreRows(store);
    sort(rows.begin(), rows.end(), rankOrder);
    int limit = k;
    if (limit > static_cast<int>(rows.size())) {
        limit = static_cast<int>(rows.size());
    }
    vector<string> lines;
    for (int pos = 0; pos < limit; pos += 1) {
        string text = "RANK " + to_string(pos + 1) + " " + rows[pos].first;
        text += " " + to_string(rows[pos].second);
        lines.push_back(text);
    }
    lines.push_back("END " + to_string(limit));
    return lines;
}
