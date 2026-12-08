#include "common.h"

static bool has_kind(const Vehicle *vehicle, const char *kind) {
    if (kind == NULL || kind[0] == '\0') {
        return true;
    }
    for (int index = 0; index < vehicle->services; ++index) {
        if (strcmp(vehicle->records[index].kind, kind) == 0) {
            return true;
        }
    }
    return false;
}

static bool before_due(const Vehicle *left, const Vehicle *right) {
    int64_t left_remaining = left->due - left->mileage;
    int64_t right_remaining = right->due - right->mileage;
    if (left_remaining != right_remaining) {
        return left_remaining < right_remaining;
    }
    return strcmp(left->id, right->id) < 0;
}

void srch_sort_due(Vehicle **items, int count, Vehicle **out) {
    for (int index = 0; index < count; ++index) {
        out[index] = items[index];
    }
    for (int index = 1; index < count; ++index) {
        Vehicle *key = out[index];
        int position = index;
        while (position > 0 && before_due(key, out[position - 1])) {
            out[position] = out[position - 1];
            position -= 1;
        }
        out[position] = key;
    }
}

void srch_history(const Vehicle *vehicle, const ServiceRecord **out, int *count) {
    int written = 0;
    for (int index = 0; index < vehicle->services; ++index) {
        out[written] = &vehicle->records[index];
        written += 1;
    }
    for (int index = 1; index < written; ++index) {
        const ServiceRecord *key = out[index];
        int position = index;
        while (position > 0 && out[position - 1]->seq < key->seq) {
            out[position] = out[position - 1];
            position -= 1;
        }
        out[position] = key;
    }
    *count = written;
}

bool srch_in_year_range(const Vehicle *vehicle, int year_min, int year_max) {
    return vehicle->year >= year_min && vehicle->year <= year_max;
}

void srch_report_select(Vehicle **items, int count, int year_min, int year_max,
                        const char *kind, Vehicle **out, int *out_count) {
    int written = 0;
    for (int index = 0; index < count; ++index) {
        Vehicle *vehicle = items[index];
        if (!srch_in_year_range(vehicle, year_min, year_max)) {
            continue;
        }
        if (!has_kind(vehicle, kind)) {
            continue;
        }
        out[written] = vehicle;
        written += 1;
    }
    *out_count = written;
}

int srch_rank(Vehicle **items, int count, const char *kind, RankRow *rows) {
    for (int index = 0; index < count; ++index) {
        Vehicle *vehicle = items[index];
        RankRow row;
        strncpy(row.id, vehicle->id, ID_LEN - 1);
        row.id[ID_LEN - 1] = '\0';
        if (kind == NULL || kind[0] == '\0') {
            row.services = vehicle->services;
            row.cost = vehicle->cost;
        } else {
            row.services = 0;
            row.cost = 0;
            for (int record = 0; record < vehicle->services; ++record) {
                if (strcmp(vehicle->records[record].kind, kind) == 0) {
                    row.services += 1;
                    row.cost += vehicle->records[record].cost;
                }
            }
        }
        rows[index] = row;
    }
    for (int index = 1; index < count; ++index) {
        RankRow key = rows[index];
        int position = index;
        while (position > 0) {
            RankRow *prior = &rows[position - 1];
            bool swap = key.services > prior->services ||
                        (key.services == prior->services && key.cost > prior->cost) ||
                        (key.services == prior->services && key.cost == prior->cost &&
                         strcmp(key.id, prior->id) < 0);
            if (!swap) {
                break;
            }
            rows[position] = *prior;
            position -= 1;
        }
        rows[position] = key;
    }
    return count;
}

int srch_collect_costs(Vehicle **items, int count, const char *kind, int64_t *costs) {
    int written = 0;
    for (int index = 0; index < count; ++index) {
        Vehicle *vehicle = items[index];
        for (int record = 0; record < vehicle->services; ++record) {
            if (kind == NULL || kind[0] == '\0' ||
                strcmp(vehicle->records[record].kind, kind) == 0) {
                costs[written] = vehicle->records[record].cost;
                written += 1;
            }
        }
    }
    return written;
}
