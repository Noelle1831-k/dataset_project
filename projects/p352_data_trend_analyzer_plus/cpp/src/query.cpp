#include "app.hpp"

using namespace std;

static size_t lower_bound_index(const vector<Point> &points, int target) {
    size_t left = 0;
    size_t right = points.size();
    while (left < right) {
        size_t middle = left + (right - left) / 2;
        if (points[middle].x < target) {
            left = middle + 1;
        } else {
            right = middle;
        }
    }
    return left;
}

vector<Point> select_range(const Series &series, int low, int high) {
    vector<Point> points = sorted_points(series);
    size_t left = lower_bound_index(points, low);
    size_t right = lower_bound_index(points, high + 1);
    vector<Point> rows;
    for (size_t index = left; index < right; index += 1) {
        rows.push_back(points[index]);
    }
    return rows;
}

bool query_range(const Store &store, const string &id, int low, int high, vector<Point> &rows) {
    const Series *series = get_series(store, id);
    if (series == NULL) {
        return false;
    }
    rows = select_range(*series, low, high);
    return true;
}

vector<const Series *> query_list(const Store &store) {
    return list_series(store);
}
