#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "mode", "distance_m",
    "base_min", "traffic_bps", "wait_min"};
static const char *const UPDATE_KEYS[] = {"id", "mode", "distance_m",
    "base_min", "traffic_bps", "wait_min"};
static const char *const FILTER_KEYS[] = {"mode", "status", "min_distance_m",
    "max_distance_m", "sort", "order", "limit"};
static const char *const ID_ONLY[] = {"id"};

static void set_error(char *error, size_t cap, const char *message) {
    if (cap > 0) {
        snprintf(error, cap, "%s", message);
    }
}

static Trip *lookup_trip(Registry *registry, const Fields *fields,
                         char *error, size_t error_cap) {
    char tid[ID_MAX];
    Trip *trip;
    if (lex_parse_id_field(fields, "id", tid, sizeof(tid), error, error_cap) != ST_OK) {
        return NULL;
    }
    trip = reg_find(registry, tid);
    if (trip == NULL) {
        snprintf(error, error_cap, "ERR NOT_FOUND id=%s", tid);
    }
    return trip;
}

bool ops_register(Registry *registry, Journal *journal, const Fields *fields,
                  char *error, size_t error_cap) {
    char tid[ID_MAX];
    char mode[8];
    int64_t distance = 0;
    int64_t base = 0;
    int64_t traffic = 0;
    int64_t wait = 0;
    int key_count = (int)(sizeof(REGISTER_KEYS) / sizeof(REGISTER_KEYS[0]));
    if (lex_check_allowed(fields, REGISTER_KEYS, key_count, error, error_cap) != ST_OK
            || lex_require_fields(fields, REGISTER_KEYS, key_count, error, error_cap) != ST_OK
            || lex_parse_id_field(fields, "id", tid, sizeof(tid), error, error_cap) != ST_OK
            || lex_parse_enum_field(fields, "mode", dom_modes, dom_mode_count,
                                    mode, sizeof(mode), error, error_cap) != ST_OK
            || lex_parse_int_field(fields, "distance_m", 0, 1000000, &distance,
                                   error, error_cap) != ST_OK
            || lex_parse_int_field(fields, "base_min", 0, 1440, &base,
                                   error, error_cap) != ST_OK
            || lex_parse_int_field(fields, "traffic_bps", 0, 10000, &traffic,
                                   error, error_cap) != ST_OK
            || lex_parse_int_field(fields, "wait_min", 0, 1440, &wait,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    if (reg_find(registry, tid) != NULL) {
        snprintf(error, error_cap, "ERR CONFLICT id=%s reason=exists", tid);
        return false;
    }
    jrn_record_absent(journal, tid);
    Trip trip = dom_create_trip(tid, mode, distance, base, traffic, wait);
    if (!reg_put(registry, &trip)) {
        set_error(error, error_cap, "ERR RANGE key=registry");
        return false;
    }
    printf("OK REGISTER id=%s status=planned estimate_min=%" PRId64 "\n",
           tid, trip.estimate_min);
    return true;
}

bool ops_update(Registry *registry, Journal *journal, const Fields *fields,
                char *error, size_t error_cap) {
    Trip *trip;
    char mode[8];
    int64_t distance;
    int64_t base;
    int64_t traffic;
    int64_t wait;
    bool mode_set = false;
    int key_count = (int)(sizeof(UPDATE_KEYS) / sizeof(UPDATE_KEYS[0]));
    if (lex_check_allowed(fields, UPDATE_KEYS, key_count, error, error_cap) != ST_OK
            || lex_require_fields(fields, ID_ONLY, 1, error, error_cap) != ST_OK) {
        return false;
    }
    trip = lookup_trip(registry, fields, error, error_cap);
    if (trip == NULL) {
        return false;
    }
    if (trip->status == 2) {
        snprintf(error, error_cap, "ERR CONFLICT id=%s reason=completed", trip->tid);
        return false;
    }
    if (fields->count == 1) {
        set_error(error, error_cap, "ERR ARG key=field");
        return false;
    }
    if (lex_field(fields, "mode") != NULL) {
        if (lex_parse_enum_field(fields, "mode", dom_modes, dom_mode_count,
                                 mode, sizeof(mode), error, error_cap) != ST_OK) {
            return false;
        }
        mode_set = true;
    }
    distance = trip->distance_m;
    base = trip->base_min;
    traffic = trip->traffic_bps;
    wait = trip->wait_min;
    if (lex_field(fields, "distance_m") != NULL
            && lex_parse_int_field(fields, "distance_m", 0, 1000000, &distance,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    if (lex_field(fields, "base_min") != NULL
            && lex_parse_int_field(fields, "base_min", 0, 1440, &base,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    if (lex_field(fields, "traffic_bps") != NULL
            && lex_parse_int_field(fields, "traffic_bps", 0, 10000, &traffic,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    if (lex_field(fields, "wait_min") != NULL
            && lex_parse_int_field(fields, "wait_min", 0, 1440, &wait,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    jrn_record_before(journal, trip);
    if (mode_set) {
        snprintf(trip->mode, sizeof(trip->mode), "%s", mode);
    }
    trip->distance_m = distance;
    trip->base_min = base;
    trip->traffic_bps = traffic;
    trip->wait_min = wait;
    dom_refresh_estimate(trip);
    printf("OK UPDATE id=%s estimate_min=%" PRId64 "\n", trip->tid, trip->estimate_min);
    return true;
}

bool ops_start(Registry *registry, Journal *journal, const Fields *fields,
               char *error, size_t error_cap) {
    Trip *trip;
    if (lex_check_allowed(fields, ID_ONLY, 1, error, error_cap) != ST_OK
            || lex_require_fields(fields, ID_ONLY, 1, error, error_cap) != ST_OK) {
        return false;
    }
    trip = lookup_trip(registry, fields, error, error_cap);
    if (trip == NULL) {
        return false;
    }
    if (trip->status != 0) {
        snprintf(error, error_cap, "ERR CONFLICT id=%s reason=state", trip->tid);
        return false;
    }
    jrn_record_before(journal, trip);
    trip->status = 1;
    printf("OK START id=%s status=active estimate_min=%" PRId64 "\n",
           trip->tid, trip->estimate_min);
    return true;
}

bool ops_complete(Registry *registry, Journal *journal, const Fields *fields,
                  char *error, size_t error_cap) {
    static const char *const COMPLETE_KEYS[] = {"id", "actual_min"};
    Trip *trip;
    int64_t actual;
    int64_t delta;
    if (lex_check_allowed(fields, COMPLETE_KEYS, 2, error, error_cap) != ST_OK
            || lex_require_fields(fields, COMPLETE_KEYS, 2, error, error_cap) != ST_OK) {
        return false;
    }
    trip = lookup_trip(registry, fields, error, error_cap);
    if (trip == NULL) {
        return false;
    }
    if (trip->status != 1) {
        snprintf(error, error_cap, "ERR CONFLICT id=%s reason=not_active", trip->tid);
        return false;
    }
    if (lex_parse_int_field(fields, "actual_min", 0, 10000, &actual,
                            error, error_cap) != ST_OK) {
        return false;
    }
    jrn_record_before(journal, trip);
    trip->actual_min = actual;
    trip->status = 2;
    delta = actual - trip->estimate_min;
    printf("OK COMPLETE id=%s status=done actual_min=%" PRId64 " delta_min=%" PRId64 "\n",
           trip->tid, actual, delta);
    if (dom_is_late(trip)) {
        printf("ALERT id=%s late_min=%" PRId64 "\n", trip->tid, dom_late_minutes(trip));
    }
    return true;
}

bool ops_remove(Registry *registry, Journal *journal, const Fields *fields,
                char *error, size_t error_cap) {
    Trip *trip;
    char tid[ID_MAX];
    if (lex_check_allowed(fields, ID_ONLY, 1, error, error_cap) != ST_OK
            || lex_require_fields(fields, ID_ONLY, 1, error, error_cap) != ST_OK) {
        return false;
    }
    trip = lookup_trip(registry, fields, error, error_cap);
    if (trip == NULL) {
        return false;
    }
    snprintf(tid, sizeof(tid), "%s", trip->tid);
    jrn_record_before(journal, trip);
    reg_remove(registry, tid);
    printf("OK REMOVE id=%s\n", tid);
    return true;
}

bool ops_filter(Registry *registry, const Fields *fields,
                char *error, size_t error_cap) {
    char mode[8] = "";
    char status[8] = "";
    char sort_key[16] = "id";
    char order[8] = "asc";
    int64_t low = 0;
    int64_t high = 1000000;
    int64_t limit = 0;
    const Trip *selected[REG_MAX];
    int count;
    int key_count = (int)(sizeof(FILTER_KEYS) / sizeof(FILTER_KEYS[0]));
    if (lex_check_allowed(fields, FILTER_KEYS, key_count, error, error_cap) != ST_OK) {
        return false;
    }
    if (lex_field(fields, "mode") != NULL
            && lex_parse_enum_field(fields, "mode", dom_modes, dom_mode_count,
                                    mode, sizeof(mode), error, error_cap) != ST_OK) {
        return false;
    }
    if (lex_field(fields, "status") != NULL
            && lex_parse_enum_field(fields, "status", dom_statuses, dom_status_count,
                                    status, sizeof(status), error, error_cap) != ST_OK) {
        return false;
    }
    if (lex_field(fields, "min_distance_m") != NULL
            && lex_parse_int_field(fields, "min_distance_m", 0, 1000000, &low,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    if (lex_field(fields, "max_distance_m") != NULL
            && lex_parse_int_field(fields, "max_distance_m", 0, 1000000, &high,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    if (low > high) {
        set_error(error, error_cap, "ERR RANGE key=distance_range");
        return false;
    }
    if (lex_field(fields, "sort") != NULL) {
        static const char *const SORT_VALUES[] = {"id", "distance", "estimate", "actual"};
        if (lex_parse_enum_field(fields, "sort", SORT_VALUES, 4, sort_key,
                                 sizeof(sort_key), error, error_cap) != ST_OK) {
            return false;
        }
    }
    if (lex_field(fields, "order") != NULL) {
        static const char *const ORDER_VALUES[] = {"asc", "desc"};
        if (lex_parse_enum_field(fields, "order", ORDER_VALUES, 2, order,
                                 sizeof(order), error, error_cap) != ST_OK) {
            return false;
        }
    }
    if (lex_field(fields, "limit") != NULL
            && lex_parse_int_field(fields, "limit", 1, 100, &limit,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    count = srch_select(registry, mode, status, low, high, sort_key, order,
                        limit, selected, REG_MAX);
    printf("FILTER count=%d\n", count);
    for (int i = 0; i < count; ++i) {
        char line[640];
        met_format_trip(selected[i], line, sizeof(line));
        printf("%s\n", line);
    }
    return true;
}

bool ops_report(Registry *registry, const Fields *fields,
                char *error, size_t error_cap) {
    char line[768];
    if (fields->count > 0) {
        snprintf(error, error_cap, "ERR ARG key=%s", fields->items[0].key);
        return false;
    }
    met_report_line(registry, line, sizeof(line));
    printf("%s\n", line);
    return true;
}

bool ops_rollback(Registry *registry, Journal *journal, const Fields *fields,
                  char *error, size_t error_cap) {
    static const char *const STEPS_ONLY[] = {"steps"};
    int64_t steps;
    int64_t restored;
    if (lex_check_allowed(fields, STEPS_ONLY, 1, error, error_cap) != ST_OK
            || lex_require_fields(fields, STEPS_ONLY, 1, error, error_cap) != ST_OK
            || lex_parse_int_field(fields, "steps", 1, 1000, &steps,
                                   error, error_cap) != ST_OK) {
        return false;
    }
    if (jrn_depth(journal) == 0) {
        set_error(error, error_cap, "ERR EMPTY what=journal");
        return false;
    }
    restored = jrn_rollback(journal, registry, steps);
    printf("OK ROLLBACK steps=%" PRId64 " restored=%" PRId64 "\n", steps, restored);
    return true;
}
