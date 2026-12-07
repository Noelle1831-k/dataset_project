#include "app.hpp"

using namespace std;

string apply_create(Store &store, History &history, const string &id, const string &label) {
    if (get_series(store, id) != NULL) {
        return "EXISTS";
    }
    if (static_cast<int>(store.series.size()) >= MAX_SERIES) {
        return "FULL";
    }
    history_record(history, store, "CREATE");
    create_series(store, id, label);
    return "OK";
}

string apply_add(Store &store, History &history, const string &id, int x, long long y) {
    Series *series = get_series(store, id);
    if (series == NULL) {
        return "ID";
    }
    if (series->points.count(x) == 0 && static_cast<int>(series->points.size()) >= MAX_POINTS) {
        return "FULL";
    }
    history_record(history, store, "ADD");
    put_point(store, id, x, y);
    return "OK";
}

string apply_del(Store &store, History &history, const string &id, int x) {
    Series *series = get_series(store, id);
    if (series == NULL) {
        return "ID";
    }
    if (series->points.count(x) == 0) {
        return "EMPTY";
    }
    history_record(history, store, "DEL");
    drop_point(store, id, x);
    return "OK";
}
