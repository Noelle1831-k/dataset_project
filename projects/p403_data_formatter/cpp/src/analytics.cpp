#include "app.hpp"

#include <algorithm>
#include <map>
#include <set>

using namespace std;

static int medianScore(const vector<int> &scores) {
    size_t n = scores.size();
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return scores[n / 2];
    }
    return (scores[n / 2 - 1] + scores[n / 2]) / 2;
}

vector<string> statsReport(const Store &store) {
    vector<Record> records = store.allRecords();
    size_t n = records.size();
    if (n == 0) {
        return {
            "COUNT 0", "ACTIVE 0", "SCORE_SUM 0", "SCORE_MEAN 0",
            "SCORE_MEDIAN 0", "SCORE_MIN 0", "SCORE_MAX 0",
            "DISTINCT_CITY 0", "DUP_NAMES 0", "TOP_CITY -"
        };
    }
    long long total = 0;
    int active = 0;
    vector<int> scores;
    set<string> cities;
    set<string> names;
    map<string, int> cityCounts;
    for (const Record &record : records) {
        total += record.score;
        active += record.active;
        scores.push_back(record.score);
        cities.insert(record.city);
        names.insert(record.name);
        cityCounts[record.city] += 1;
    }
    sort(scores.begin(), scores.end());
    string topCity = cityCounts.begin()->first;
    int topCount = cityCounts.begin()->second;
    for (const auto &entry : cityCounts) {
        if (entry.second > topCount || (entry.second == topCount && entry.first < topCity)) {
            topCity = entry.first;
            topCount = entry.second;
        }
    }
    return {
        "COUNT " + to_string(n),
        "ACTIVE " + to_string(active),
        "SCORE_SUM " + to_string(total),
        "SCORE_MEAN " + to_string(total / static_cast<long long>(n)),
        "SCORE_MEDIAN " + to_string(medianScore(scores)),
        "SCORE_MIN " + to_string(scores.front()),
        "SCORE_MAX " + to_string(scores.back()),
        "DISTINCT_CITY " + to_string(cities.size()),
        "DUP_NAMES " + to_string(n - names.size()),
        "TOP_CITY " + topCity
    };
}
