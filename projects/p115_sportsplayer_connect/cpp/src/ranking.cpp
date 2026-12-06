#include "app.hpp"

using namespace std;

namespace {

const int SPAN = 10;
const int OVERLAP_WEIGHT = 2;
const int PROXIMITY_WEIGHT = 100;

}  // namespace

int score_of(int overlap, int gap) {
    int proximity = SPAN - gap;
    if (proximity < 0) {
        proximity = 0;
    }
    return overlap * OVERLAP_WEIGHT + proximity * PROXIMITY_WEIGHT;
}

bool row_before(const Row &first, const Row &second) {
    if (first.score != second.score) {
        return first.score > second.score;
    }
    if (first.overlap != second.overlap) {
        return first.overlap > second.overlap;
    }
    if (first.gap != second.gap) {
        return first.gap < second.gap;
    }
    return first.pid < second.pid;
}

vector<Row> sort_rows(vector<Row> rows) {
    sort(rows.begin(), rows.end(),
         [](const Row &first, const Row &second) {
             return row_before(first, second);
         });
    return rows;
}

vector<Row> take_top(vector<Row> rows, int limit) {
    if (limit <= 0) {
        return vector<Row>();
    }
    if ((int)rows.size() <= limit) {
        return sort_rows(rows);
    }
    vector<Row> ordered;
    for (int i = 0; i < (int)rows.size(); i++) {
        int pos = 0;
        while (pos < (int)ordered.size()) {
            if (row_before(rows[i], ordered[pos])) {
                break;
            }
            pos++;
        }
        if (pos >= limit) {
            continue;
        }
        ordered.insert(ordered.begin() + pos, rows[i]);
        while ((int)ordered.size() > limit) {
            ordered.pop_back();
        }
    }
    return ordered;
}
