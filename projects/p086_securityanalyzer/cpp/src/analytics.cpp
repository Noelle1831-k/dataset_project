#include "app.hpp"

using namespace std;

long long lowerMedian(const vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<long long> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) / 2;
    return ordered[index];
}

int criticalCount(Store &store) {
    int count = 0;
    vector<Vuln *> rows = openFindings(store);
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i]->severity == 4) {
            count += 1;
        }
    }
    return count;
}

string auditSummary(Store &store) {
    vector<pair<string, long long> > rows = scoreRows(store);
    long long total = 0;
    vector<long long> scores;
    for (size_t i = 0; i < rows.size(); i += 1) {
        total += rows[i].second;
        scores.push_back(rows[i].second);
    }
    int assets = store.assetCount();
    long long mean = 0;
    if (assets > 0) {
        mean = total / assets;
    }
    long long median = lowerMedian(scores);
    int vulns = store.vulnCount();
    int opened = static_cast<int>(openFindings(store).size());
    int patched = vulns - opened;
    string text = "AUDIT assets=" + to_string(assets);
    text += " vulns=" + to_string(vulns);
    text += " unpatched=" + to_string(opened);
    text += " patched=" + to_string(patched);
    text += " total_risk=" + to_string(total);
    text += " mean_risk=" + to_string(mean);
    text += " median_risk=" + to_string(median);
    text += " critical=" + to_string(criticalCount(store));
    return text;
}
