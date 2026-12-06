#include "app.hpp"

#include <algorithm>

using namespace std;

static int medianOf(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

static int meanOf(int total, int count) {
    if (count == 0) {
        return 0;
    }
    return total / count;
}

static vector<string> mediumLine(const string &code, const vector<Item> &recs) {
    int count = 0;
    int sum = 0;
    int best = 0;
    vector<int> values;
    for (const Item &rec : recs) {
        if (rec.medium != code) {
            continue;
        }
        count += 1;
        sum += rec.score;
        values.push_back(rec.score);
        if (rec.score > best) {
            best = rec.score;
        }
    }
    return {"M " + code + " " + to_string(count) + " " + to_string(sum) + " " +
            to_string(meanOf(sum, count)) + " " + to_string(medianOf(values)) + " " +
            to_string(best)};
}

vector<string> summarize(Store &st) {
    vector<Item> recs = st.ordered();
    int total = (int)recs.size();
    int scoreSum = 0;
    int best = 0;
    vector<int> values;
    for (const Item &rec : recs) {
        scoreSum += rec.score;
        values.push_back(rec.score);
        if (rec.score > best) {
            best = rec.score;
        }
    }
    vector<string> lines;
    lines.push_back("STATS " + to_string(total) + " " + to_string(st.cultureCount()) + " " +
                    to_string(scoreSum) + " " + to_string(meanOf(scoreSum, total)) + " " +
                    to_string(medianOf(values)) + " " + to_string(best));
    const string codes[4] = {"LIT", "MUS", "ART", "FILM"};
    for (int i = 0; i < 4; i += 1) {
        vector<string> part = mediumLine(codes[i], recs);
        lines.push_back(part[0]);
    }
    return lines;
}
