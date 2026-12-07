#include "app.hpp"

using namespace std;

int lower_median(const vector<int> &values) {
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

static vector<string> score_stats(const Store &store) {
    vector<int> scores;
    vector<Record> rows = store.all();
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i].score >= 0) {
            scores.push_back(rows[i].score);
        }
    }
    sort(scores.begin(), scores.end());
    if (scores.empty()) {
        return vector<string>(1, "SCORE min=- max=- mean=- median=- q1=- q3=-");
    }
    int total = 0;
    for (size_t i = 0; i < scores.size(); i += 1) {
        total += scores[i];
    }
    int mean = total / static_cast<int>(scores.size());
    int median = lower_median(scores);
    size_t half = scores.size() / 2;
    int q1 = scores[0];
    int q3 = scores[0];
    if (half > 0) {
        vector<int> lower(scores.begin(), scores.begin() + half);
        vector<int> upper(scores.end() - half, scores.end());
        q1 = lower_median(lower);
        q3 = lower_median(upper);
    }
    int iqr = q3 - q1;
    int low2 = 2 * q1 - 3 * iqr;
    int high2 = 2 * q3 + 3 * iqr;
    string line = "SCORE min=" + to_string(scores[0]) + " max=" +
        to_string(scores[scores.size() - 1]) + " mean=" + to_string(mean) +
        " median=" + to_string(median) + " q1=" + to_string(q1) +
        " q3=" + to_string(q3);
    vector<string> outliers;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i].score < 0) {
            continue;
        }
        int twice = 2 * rows[i].score;
        if (twice < low2 || twice > high2) {
            outliers.push_back(to_string(rows[i].id));
        }
    }
    string ids = "-";
    if (!outliers.empty()) {
        ids = outliers[0];
        for (size_t i = 1; i < outliers.size(); i += 1) {
            ids += "," + outliers[i];
        }
    }
    return vector<string>{line, "OUTLIERS count=" + to_string(outliers.size()) +
        " ids=" + ids};
}

static string city_stats(const Store &store) {
    map<string, int> counts;
    vector<Record> rows = store.all();
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i].city != "_") {
            counts[rows[i].city] += 1;
        }
    }
    if (counts.empty()) {
        return "CITIES unique=0 top=-:0";
    }
    vector<pair<string, int>> ordered(counts.begin(), counts.end());
    sort(ordered.begin(), ordered.end(), [](const pair<string, int> &a,
        const pair<string, int> &b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    return "CITIES unique=" + to_string(counts.size()) + " top=" +
        ordered[0].first + ":" + to_string(ordered[0].second);
}

vector<string> profile_report(const Store &store) {
    int missing_name = 0;
    int missing_score = 0;
    int missing_city = 0;
    vector<Record> rows = store.all();
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i].name == "_") {
            missing_name += 1;
        }
        if (rows[i].score < 0) {
            missing_score += 1;
        }
        if (rows[i].city == "_") {
            missing_city += 1;
        }
    }
    vector<string> lines;
    lines.push_back("COUNT " + to_string(store.count()));
    lines.push_back("MISSING name=" + to_string(missing_name) + " score=" +
        to_string(missing_score) + " city=" + to_string(missing_city));
    vector<string> scores = score_stats(store);
    for (size_t i = 0; i < scores.size(); i += 1) {
        lines.push_back(scores[i]);
    }
    lines.push_back(city_stats(store));
    return lines;
}
