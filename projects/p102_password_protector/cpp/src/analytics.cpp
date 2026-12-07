#include "app.hpp"

using namespace std;

int medianScore(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

string statsReport(Vault &vault) {
    vector<Entry> entries = vault.allEntries();
    if (entries.empty()) {
        return "STATS 0 0 0 0 0 0 0 0";
    }
    vector<int> scores;
    int scoreSum = 0;
    int weak = 0;
    map<int64_t, int> secretCounts;
    for (size_t i = 0; i < entries.size(); i += 1) {
        scores.push_back(entries[i].score);
        scoreSum += entries[i].score;
        if (entries[i].score < 50) {
            weak += 1;
        }
        secretCounts[entries[i].fingerprint] += 1;
    }
    int total = static_cast<int>(entries.size());
    int average = scoreSum / total;
    int maximum = *max_element(scores.begin(), scores.end());
    int minimum = *min_element(scores.begin(), scores.end());
    int reuseCount = 0;
    for (size_t i = 0; i < entries.size(); i += 1) {
        if (secretCounts[entries[i].fingerprint] > 1) {
            reuseCount += 1;
        }
    }
    int unique = static_cast<int>(secretCounts.size());
    int median = medianScore(scores);
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "STATS %d %d %d %d %d %d %d %d",
             total, average, median, maximum, minimum, weak, reuseCount, unique);
    return string(buffer);
}
