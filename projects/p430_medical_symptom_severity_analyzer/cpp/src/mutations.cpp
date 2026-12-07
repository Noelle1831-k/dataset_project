#include "app.hpp"

using namespace std;

MutationResult create_record(Store &store, const string &sym, int day,
                             int severity, int duration) {
    MutationResult result;
    result.ok = false;
    result.error.clear();
    result.action.kind.clear();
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
    if (store.find_pair(sym, day) != NULL) {
        result.error = "DUP";
        return result;
    }
    Record rec = store.add(sym, day, severity, duration);
    result.ok = true;
    result.action.kind = "LOG";
    result.action.rec = rec;
    return result;
}

MutationResult update_record(Store &store, int record_id, int severity,
                             int duration) {
    MutationResult result;
    result.ok = false;
    result.error.clear();
    result.action.kind.clear();
    if (record_id <= 0) {
        result.error = "ARG";
        return result;
    }
    if (!valid_severity(severity) || !valid_duration(duration)) {
        result.error = "ARG";
        return result;
    }
    Record *old = store.find_id(record_id);
    if (old == NULL) {
        result.error = "NOTFOUND";
        return result;
    }
    Record snapshot = *old;
    old->severity = severity;
    old->duration = duration;
    result.ok = true;
    result.action.kind = "UPDATE";
    result.action.rec = snapshot;
    return result;
}

MutationResult delete_record(Store &store, int record_id) {
    MutationResult result;
    result.ok = false;
    result.error.clear();
    result.action.kind.clear();
    if (record_id <= 0) {
        result.error = "ARG";
        return result;
    }
    Record *old = store.find_id(record_id);
    if (old == NULL) {
        result.error = "NOTFOUND";
        return result;
    }
    Record snapshot = *old;
    store.remove_id(record_id);
    result.ok = true;
    result.action.kind = "DELETE";
    result.action.rec = snapshot;
    return result;
}
