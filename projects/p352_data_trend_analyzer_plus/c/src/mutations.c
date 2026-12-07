#include "app.h"

const char *apply_create(Store *st, History *hist, const char *id, const char *label)
{
    if (store_find(st, id) != NULL) {
        return "EXISTS";
    }
    if (st->count >= MAX_SERIES) {
        return "FULL";
    }
    history_record(hist, st, "CREATE");
    store_create_series(st, id, label);
    return "OK";
}

const char *apply_add(Store *st, History *hist, const char *id, int x, int y)
{
    Series *sr = store_find(st, id);
    if (sr == NULL) {
        return "ID";
    }
    int at = point_find(sr, x);
    if (at < 0 && sr->count >= MAX_POINTS) {
        return "FULL";
    }
    history_record(hist, st, "ADD");
    int code = point_set(st, id, x, y);
    return code == 1 ? "OK" : "FULL";
}

const char *apply_del(Store *st, History *hist, const char *id, int x)
{
    Series *sr = store_find(st, id);
    if (sr == NULL) {
        return "ID";
    }
    if (point_find(sr, x) < 0) {
        return "EMPTY";
    }
    history_record(hist, st, "DEL");
    int code = point_drop(st, id, x);
    return code == 1 ? "OK" : "EMPTY";
}
