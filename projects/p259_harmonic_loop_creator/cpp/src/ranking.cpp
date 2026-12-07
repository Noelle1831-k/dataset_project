#include "app.hpp"

#include <algorithm>

using namespace std;

int tritonePairs(const vector<int> &intervals) {
    int count = 0;
    for (size_t left = 0; left < intervals.size(); left += 1) {
        for (size_t right = left + 1; right < intervals.size(); right += 1) {
            if ((intervals[right] - intervals[left]) % 12 == 6) {
                count += 1;
            }
        }
    }
    return count;
}

int secondGaps(const vector<int> &intervals) {
    int count = 0;
    for (size_t index = 1; index < intervals.size(); index += 1) {
        int gap = intervals[index] - intervals[index - 1];
        if (gap <= 2) {
            count += 1;
        }
    }
    return count;
}

int tensionScore(int root, const string &quality) {
    const vector<int> &intervals = QUALITIES.at(quality);
    int span = intervals.back() - intervals.front();
    int score = 4 * static_cast<int>(intervals.size());
    score += 3 * tritonePairs(intervals);
    score += 2 * span;
    score -= secondGaps(intervals);
    score += (root * 7) % 5;
    return score;
}

struct Scored {
    int score;
    string id;
    int pos;
};

struct RankOrder {
    bool operator()(const Scored &left, const Scored &right) const {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    }
};

vector<string> rankSteps(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    int top = 0;
    if (!parseInteger(args[0], 1, 64, top)) {
        return {"ERR RANGE"};
    }
    vector<Scored> scored;
    for (size_t index = 0; index < store.steps.size(); index += 1) {
        const Step &step = store.steps[index];
        scored.push_back({tensionScore(step.root, step.quality), step.id, static_cast<int>(index)});
    }
    sort(scored.begin(), scored.end(), RankOrder());
    vector<string> rows;
    int limit = top < static_cast<int>(scored.size()) ? top : static_cast<int>(scored.size());
    for (int offset = 0; offset < limit; offset += 1) {
        const Scored &row = scored[static_cast<size_t>(offset)];
        rows.push_back(to_string(row.pos) + " " + row.id + " " + to_string(row.score));
    }
    vector<string> out;
    out.push_back("RANK " + to_string(rows.size()));
    for (const string &row : rows) {
        out.push_back(row);
    }
    out.push_back("END");
    return out;
}
