#include "app.h"

static long long cost_per_1000(const Vehicle *vehicle) {
    long long denominator = vehicle->odometer;
    if (denominator < 1) {
        denominator = 1;
    }
    return (vehicle->total_cost * 1000) / denominator;
}

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    Vehicle *left = *(Vehicle **)left_ptr;
    Vehicle *right = *(Vehicle **)right_ptr;
    if (left->total_cost != right->total_cost) {
        if (left->total_cost > right->total_cost) {
            return -1;
        }
        return 1;
    }
    if (left->service_count != right->service_count) {
        if (left->service_count > right->service_count) {
            return -1;
        }
        return 1;
    }
    return strcmp(left->vid, right->vid);
}

RankRow rank_row(long long rank, Vehicle *vehicle) {
    RankRow row;
    memset(&row, 0, sizeof(row));
    row.rank = rank;
    snprintf(row.vid, sizeof(row.vid), "%s", vehicle->vid);
    row.metric = cost_per_1000(vehicle);
    row.total_cost = vehicle->total_cost;
    row.count = vehicle->service_count;
    return row;
}

RankRow *ranked_rows(Store *store, long long top, int *out_count) {
    int count = store_count(store);
    if (count == 0) {
        *out_count = 0;
        return NULL;
    }
    Vehicle **vehicles = (Vehicle **)malloc(sizeof(Vehicle *) * (size_t)count);
    if (vehicles == NULL) {
        *out_count = 0;
        return NULL;
    }
    int i = 0;
    while (i < count) {
        vehicles[i] = store_at(store, i);
        i++;
    }
    qsort(vehicles, (size_t)count, sizeof(Vehicle *), rank_compare);
    int shown = count;
    if ((long long)shown > top) {
        shown = (int)top;
    }
    RankRow *rows = (RankRow *)malloc(sizeof(RankRow) * (size_t)shown);
    if (rows == NULL) {
        free(vehicles);
        *out_count = 0;
        return NULL;
    }
    i = 0;
    while (i < shown) {
        rows[i] = rank_row((long long)(i + 1), vehicles[i]);
        i++;
    }
    free(vehicles);
    *out_count = shown;
    return rows;
}
