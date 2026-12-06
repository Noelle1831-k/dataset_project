#include "app.h"

static void copy_str(char *dst, const char *src, int cap) {
    if (src == NULL) {
        dst[0] = '\0';
        return;
    }
    snprintf(dst, (size_t)cap, "%s", src);
}

static Patient build_patient(char *args[], long long age,
                             long long adh, long long phy, long long fol) {
    Patient record;
    memset(&record, 0, sizeof(record));
    copy_str(record.id, args[0], MAX_ID);
    copy_str(record.name, args[1], MAX_NAME);
    copy_str(record.plan, args[3], MAX_PLAN);
    record.age = age;
    record.adh = adh;
    record.phy = phy;
    record.fol = fol;
    return record;
}

static void fill_entry(Entry *entry, const char *kind, const char *pid,
                       int has_record, const Patient *record) {
    memset(entry, 0, sizeof(Entry));
    copy_str(entry->kind, kind, 8);
    copy_str(entry->id, pid, MAX_ID);
    entry->has_record = has_record;
    if (record != NULL) {
        entry->record = *record;
    }
}

const char *cmd_add(Store *store, char *args[], int argc, Entry *entry) {
    if (argc != 7) {
        return "ERR ARGS";
    }
    long long age = 0;
    long long adh = 0;
    long long phy = 0;
    long long fol = 0;
    if (!to_int(args[2], &age) || !to_int(args[4], &adh)
        || !to_int(args[5], &phy) || !to_int(args[6], &fol)) {
        return "ERR ARGS";
    }
    if (!valid_plan(args[3])) {
        return "ERR PLAN";
    }
    if (!in_range(age, LOW_AGE, HIGH_AGE)) {
        return "ERR RANGE";
    }
    if (!in_range(adh, LOW_BP, HIGH_BP)) {
        return "ERR RANGE";
    }
    if (!in_range(phy, LOW_BP, HIGH_BP)) {
        return "ERR RANGE";
    }
    if (!in_range(fol, LOW_BP, HIGH_BP)) {
        return "ERR RANGE";
    }
    if (store_has(store, args[0])) {
        return "ERR DUP";
    }
    Patient record = build_patient(args, age, adh, phy, fol);
    store_insert(store, &record);
    fill_entry(entry, "add", args[0], 0, &record);
    return "OK";
}

const char *cmd_milestone(Store *store, char *args[], int argc, Entry *entry) {
    if (argc != 3) {
        return "ERR ARGS";
    }
    long long value = 0;
    if (!to_int(args[2], &value)) {
        return "ERR ARGS";
    }
    if (!valid_kind(args[1])) {
        return "ERR KIND";
    }
    if (!in_range(value, LOW_BP, HIGH_BP)) {
        return "ERR RANGE";
    }
    Patient *record = store_get(store, args[0]);
    if (record == NULL) {
        return "ERR NOENT";
    }
    fill_entry(entry, "set", args[0], 1, record);
    if (strcmp(args[1], "adh") == 0) {
        record->adh = value;
    } else if (strcmp(args[1], "phy") == 0) {
        record->phy = value;
    } else {
        record->fol = value;
    }
    return "OK";
}

const char *cmd_update(Store *store, char *args[], int argc, Entry *entry) {
    if (argc != 3) {
        return "ERR ARGS";
    }
    Patient *record = store_get(store, args[0]);
    if (strcmp(args[1], "name") == 0) {
        if (record == NULL) {
            return "ERR NOENT";
        }
        fill_entry(entry, "set", args[0], 1, record);
        copy_str(record->name, args[2], MAX_NAME);
        return "OK";
    }
    if (strcmp(args[1], "age") == 0) {
        long long value = 0;
        if (!to_int(args[2], &value)) {
            return "ERR ARGS";
        }
        if (!in_range(value, LOW_AGE, HIGH_AGE)) {
            return "ERR RANGE";
        }
        if (record == NULL) {
            return "ERR NOENT";
        }
        fill_entry(entry, "set", args[0], 1, record);
        record->age = value;
        return "OK";
    }
    if (strcmp(args[1], "plan") == 0) {
        if (!valid_plan(args[2])) {
            return "ERR PLAN";
        }
        if (record == NULL) {
            return "ERR NOENT";
        }
        fill_entry(entry, "set", args[0], 1, record);
        copy_str(record->plan, args[2], MAX_PLAN);
        return "OK";
    }
    return "ERR FIELD";
}

const char *cmd_delete(Store *store, char *args[], int argc, Entry *entry) {
    if (argc != 1) {
        return "ERR ARGS";
    }
    Patient saved;
    memset(&saved, 0, sizeof(saved));
    if (!store_remove(store, args[0], &saved)) {
        return "ERR NOENT";
    }
    fill_entry(entry, "del", args[0], 1, &saved);
    return "OK";
}
