#include "common.h"

const char *dom_status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_VALUE: return "VALUE";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_CAPACITY: return "CAPACITY";
        default: return "OK";
    }
}

StatusCode dom_build_vehicle(Vehicle *vehicle, const char *id, const char *make,
                             int year, int64_t mileage, int64_t interval) {
    if (year < YEAR_MIN || year > YEAR_MAX || mileage < 0 || mileage > MILEAGE_MAX ||
        interval < INTERVAL_MIN || interval > INTERVAL_MAX) {
        return ST_RANGE;
    }
    memset(vehicle, 0, sizeof(Vehicle));
    strncpy(vehicle->id, id, ID_LEN - 1);
    strncpy(vehicle->make, make, MAKE_LEN - 1);
    vehicle->year = year;
    vehicle->mileage = mileage;
    vehicle->interval = interval;
    vehicle->due = mileage + interval;
    vehicle->cost = 0;
    vehicle->services = 0;
    strcpy(vehicle->last_type, "-");
    return ST_OK;
}

StatusCode dom_make_record(ServiceRecord *record, const Vehicle *vehicle, int seq,
                           const char *kind, int64_t km, int64_t cost) {
    if (km < vehicle->mileage || km > MILEAGE_MAX || cost < 0 || cost > COST_MAX) {
        return ST_RANGE;
    }
    memset(record, 0, sizeof(ServiceRecord));
    record->seq = seq;
    strncpy(record->kind, kind, KIND_LEN - 1);
    record->km = km;
    record->cost = cost;
    return ST_OK;
}

StatusCode dom_normalize_type(const char *raw, char *out, size_t out_size) {
    if (strcmp(raw, "oil") == 0 || strcmp(raw, "tire") == 0 ||
        strcmp(raw, "brake") == 0 || strcmp(raw, "inspection") == 0) {
        if (strlen(raw) >= out_size) {
            return ST_VALUE;
        }
        strcpy(out, raw);
        return ST_OK;
    }
    return ST_VALUE;
}

const char *dom_due_status(int64_t remaining, int64_t interval) {
    if (remaining <= 0) {
        return "OVERDUE";
    }
    if (remaining <= interval / 4) {
        return "SOON";
    }
    return "OK";
}
