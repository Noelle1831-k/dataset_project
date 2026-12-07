#include "app.h"

MutationResult create_record(Store *store, const char *sym, int day,
                             int severity, int duration) {
    MutationResult result;
    result.ok = false;
    result.error = NULL;
    result.kind = 0;
    memset(&result.rec, 0, sizeof(result.rec));
    if (!is_sym(sym)) {
        result.error = "SYM";
        return result;
    }
    if (!valid_day(day)) {
        result.error = "ARG";
        return result;
    }
    if (!valid_severity(severity) || !valid_duration(duration)) {
        result.error = "ARG";
        return result;
    }
    if (store_find_pair(store, sym, day) != NULL) {
        result.error = "DUP";
        return result;
    }
    if (!store_add(store, sym, day, severity, duration, &result.rec)) {
        result.error = "ARG";
        return result;
    }
    result.ok = true;
    result.kind = KIND_LOG;
    return result;
}

MutationResult update_record(Store *store, int record_id, int severity,
                             int duration) {
    MutationResult result;
    result.ok = false;
    result.error = NULL;
    result.kind = 0;
    memset(&result.rec, 0, sizeof(result.rec));
    if (record_id <= 0) {
        result.error = "ARG";
        return result;
    }
    if (!valid_severity(severity) || !valid_duration(duration)) {
        result.error = "ARG";
        return result;
    }
    Record *old = store_find_id(store, record_id);
    if (old == NULL) {
        result.error = "NOTFOUND";
        return result;
    }
    result.rec = *old;
    old->severity = severity;
    old->duration = duration;
    result.ok = true;
    result.kind = KIND_UPDATE;
    return result;
}

MutationResult delete_record(Store *store, int record_id) {
    MutationResult result;
    result.ok = false;
    result.error = NULL;
    result.kind = 0;
    memset(&result.rec, 0, sizeof(result.rec));
    if (record_id <= 0) {
        result.error = "ARG";
        return result;
    }
    Record *old = store_find_id(store, record_id);
    if (old == NULL) {
        result.error = "NOTFOUND";
        return result;
    }
    result.rec = *old;
    store_remove_id(store, record_id);
    result.ok = true;
    result.kind = KIND_DELETE;
    return result;
}
