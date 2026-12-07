#include "app.hpp"

#include <algorithm>
#include <vector>

using namespace std;

int accuracyBp(const Exercise &item) {
    if (item.attempts == 0) {
        return 0;
    }
    return static_cast<int>((static_cast<long long>(item.correct) * 10000)
                            / item.attempts);
}

static bool rankBefore(const Exercise *left, const Exercise *right) {
    int leftAccuracy = accuracyBp(*left);
    int rightAccuracy = accuracyBp(*right);
    if (leftAccuracy != rightAccuracy) {
        return leftAccuracy > rightAccuracy;
    }
    if (left->attempts != right->attempts) {
        return left->attempts > right->attempts;
    }
    return left->id < right->id;
}

vector<Exercise *> rankingTop(Store &store, int low, int high, int limit) {
    vector<Exercise *> rows = queryMatching(store, low, high);
    sort(rows.begin(), rows.end(), rankBefore);
    if (limit > 0 && limit < static_cast<int>(rows.size())) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
