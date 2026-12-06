#include "app.hpp"

Outcome applyAdd(Store &store, History &hist, const std::string &pid,
                 const std::string &metric, const std::string &value_token) {
    Outcome result;
    result.ok = false;
    if (!validIdent(pid, MAX_ID_LEN) || !validIdent(metric, MAX_METRIC_LEN)) {
        result.payload = "ERR ID";
        return result;
    }
    long long value = 0;
    if (!parseInteger(value_token, value) || !inValueRange(value)) {
        result.payload = "ERR ARG";
        return result;
    }
    if (findPoint(store, pid) != NULL) {
        result.payload = "ERR DUP";
        return result;
    }
    if (!insertPoint(store, pid, metric, value)) {
        result.payload = "ERR CAP";
        return result;
    }
    HistoryEntry entry;
    entry.kind = "ADD";
    entry.id = pid;
    entry.metric = "";
    entry.old_value = 0;
    entry.value = 0;
    recordEntry(hist, entry);
    result.ok = true;
    result.payload = pid;
    return result;
}

Outcome applyUpd(Store &store, History &hist, const std::string &pid,
                 const std::string &value_token) {
    Outcome result;
    result.ok = false;
    if (!validIdent(pid, MAX_ID_LEN)) {
        result.payload = "ERR ID";
        return result;
    }
    long long value = 0;
    if (!parseInteger(value_token, value) || !inValueRange(value)) {
        result.payload = "ERR ARG";
        return result;
    }
    const Point *item = findPoint(store, pid);
    if (item == NULL) {
        result.payload = "ERR NOTFOUND";
        return result;
    }
    long long old_value = 0;
    overwriteValue(store, pid, value, old_value);
    HistoryEntry entry;
    entry.kind = "UPD";
    entry.id = pid;
    entry.metric = "";
    entry.old_value = old_value;
    entry.value = value;
    recordEntry(hist, entry);
    result.ok = true;
    result.payload = pid;
    return result;
}

Outcome applyDel(Store &store, History &hist, const std::string &pid) {
    Outcome result;
    result.ok = false;
    if (!validIdent(pid, MAX_ID_LEN)) {
        result.payload = "ERR ID";
        return result;
    }
    const Point *item = findPoint(store, pid);
    if (item == NULL) {
        result.payload = "ERR NOTFOUND";
        return result;
    }
    Point removed;
    removePoint(store, pid, removed);
    HistoryEntry entry;
    entry.kind = "DEL";
    entry.id = pid;
    entry.metric = removed.metric;
    entry.old_value = 0;
    entry.value = removed.value;
    recordEntry(hist, entry);
    result.ok = true;
    result.payload = pid;
    return result;
}
