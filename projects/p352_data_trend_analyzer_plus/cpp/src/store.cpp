#include "app.hpp"

using namespace std;

Store empty_store() {
    return Store();
}

bool create_series(Store &store, const string &id, const string &label) {
    if (store.series.count(id) > 0 || static_cast<int>(store.series.size()) >= MAX_SERIES) {
        return false;
    }
    Series series;
    series.id = id;
    series.label = label;
    store.series[id] = series;
    return true;
}

Series *get_series(Store &store, const string &id) {
    map<string, Series>::iterator found = store.series.find(id);
    if (found == store.series.end()) {
        return NULL;
    }
    return &found->second;
}

const Series *get_series(const Store &store, const string &id) {
    map<string, Series>::const_iterator found = store.series.find(id);
    if (found == store.series.end()) {
        return NULL;
    }
    return &found->second;
}

string put_point(Store &store, const string &id, int x, long long y) {
    Series *series = get_series(store, id);
    if (series == NULL) {
        return "ID";
    }
    if (series->points.count(x) == 0 && static_cast<int>(series->points.size()) >= MAX_POINTS) {
        return "FULL";
    }
    series->points[x] = y;
    return "OK";
}

string drop_point(Store &store, const string &id, int x) {
    Series *series = get_series(store, id);
    if (series == NULL) {
        return "ID";
    }
    if (series->points.count(x) == 0) {
        return "EMPTY";
    }
    series->points.erase(x);
    return "OK";
}

vector<Point> sorted_points(const Series &series) {
    vector<Point> rows;
    for (map<int, long long>::const_iterator it = series.points.begin(); it != series.points.end(); ++it) {
        Point point;
        point.x = it->first;
        point.y = it->second;
        rows.push_back(point);
    }
    return rows;
}

size_t series_count(const Series &series) {
    return series.points.size();
}

vector<const Series *> list_series(const Store &store) {
    vector<const Series *> rows;
    for (map<string, Series>::const_iterator it = store.series.begin(); it != store.series.end(); ++it) {
        rows.push_back(&it->second);
    }
    return rows;
}

Store clone_store(const Store &store) {
    Store copy = store;
    return copy;
}
