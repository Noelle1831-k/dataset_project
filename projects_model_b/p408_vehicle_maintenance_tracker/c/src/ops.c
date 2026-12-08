#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "make", "year", "mileage", "interval"};
static const char *SERVICE_KEYS[] = {"id", "type", "km", "cost"};

StatusCode ops_register(Registry *registry, Journal *journal, const Parsed *parsed,
                        char *out, size_t out_size) {
    StatusCode status = lex_check_exact(parsed, REGISTER_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    char id[ID_LEN];
    char make[MAKE_LEN];
    int64_t year_value = 0;
    int64_t mileage = 0;
    int64_t interval = 0;
    status = lex_decode_text(lex_get(parsed, "id"), 1, 16, ID_LEN, id);
    if (status == ST_OK) {
        status = lex_decode_text(lex_get(parsed, "make"), 1, 20, MAKE_LEN, make);
    }
    if (status == ST_OK) {
        status = lex_decode_int(lex_get(parsed, "year"), YEAR_MIN, YEAR_MAX, &year_value);
    }
    if (status == ST_OK) {
        status = lex_decode_int(lex_get(parsed, "mileage"), 0, MILEAGE_MAX, &mileage);
    }
    if (status == ST_OK) {
        status = lex_decode_int(lex_get(parsed, "interval"), INTERVAL_MIN, INTERVAL_MAX, &interval);
    }
    if (status != ST_OK) {
        return status;
    }
    Vehicle vehicle;
    status = dom_build_vehicle(&vehicle, id, make, (int)year_value, mileage, interval);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(registry, &vehicle);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record_register(journal, id);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, out_size, "OK REGISTER id=%s year=%d due=%lld", id, (int)year_value,
             (long long)vehicle.due);
    return ST_OK;
}

StatusCode ops_service(Registry *registry, Journal *journal, const Parsed *parsed,
                       char *out, size_t out_size) {
    StatusCode status = lex_check_exact(parsed, SERVICE_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    char id[ID_LEN];
    char kind[KIND_LEN];
    int64_t km = 0;
    int64_t cost = 0;
    status = lex_decode_text(lex_get(parsed, "id"), 1, 16, ID_LEN, id);
    if (status == ST_OK) {
        status = dom_normalize_type(lex_get(parsed, "type"), kind, KIND_LEN);
    }
    if (status == ST_OK) {
        status = lex_decode_int(lex_get(parsed, "km"), 0, MILEAGE_MAX, &km);
    }
    if (status == ST_OK) {
        status = lex_decode_int(lex_get(parsed, "cost"), 0, COST_MAX, &cost);
    }
    if (status != ST_OK) {
        return status;
    }
    Vehicle *vehicle = reg_find(registry, id);
    if (vehicle == NULL) {
        return ST_NOT_FOUND;
    }
    if (vehicle->services >= MAX_RECORDS) {
        return ST_CAPACITY;
    }
    ServiceRecord record;
    status = dom_make_record(&record, vehicle, vehicle->services + 1, kind, km, cost);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record_service(journal, vehicle);
    if (status != ST_OK) {
        return status;
    }
    vehicle->records[vehicle->services] = record;
    vehicle->services += 1;
    vehicle->mileage = km;
    vehicle->cost += cost;
    strncpy(vehicle->last_type, kind, KIND_LEN - 1);
    vehicle->last_type[KIND_LEN - 1] = '\0';
    vehicle->due += vehicle->interval;
    snprintf(out, out_size, "OK SERVICE id=%s type=%s km=%lld cost=%lld count=%d due=%lld",
             id, kind, (long long)km, (long long)cost, vehicle->services,
             (long long)vehicle->due);
    return ST_OK;
}

void ops_due_state(const Vehicle *vehicle, int64_t *remaining, const char **status) {
    *remaining = vehicle->due - vehicle->mileage;
    *status = dom_due_status(*remaining, vehicle->interval);
}
