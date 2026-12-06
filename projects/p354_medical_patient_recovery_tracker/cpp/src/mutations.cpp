#include "app.hpp"

static Entry make_entry(const std::string &kind, const std::string &pid,
                        bool has_record, const Patient &record) {
    Entry entry;
    entry.kind = kind;
    entry.id = pid;
    entry.has_record = has_record;
    entry.record = record;
    return entry;
}

std::string cmd_add(Store &store, const std::vector<std::string> &args, Entry &entry) {
    if (args.size() != 7) {
        return "ERR ARGS";
    }
    long long age = 0;
    long long adh = 0;
    long long phy = 0;
    long long fol = 0;
    if (!to_int(args[2], age) || !to_int(args[4], adh)
        || !to_int(args[5], phy) || !to_int(args[6], fol)) {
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
    Patient record = make_patient(args[0], args[1], age, args[3], adh, phy, fol);
    store_insert(store, record);
    entry = make_entry("add", args[0], false, record);
    return "OK";
}

std::string cmd_milestone(Store &store, const std::vector<std::string> &args, Entry &entry) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    long long value = 0;
    if (!to_int(args[2], value)) {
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
    entry = make_entry("set", args[0], true, *record);
    if (args[1] == "adh") {
        record->adh = value;
    } else if (args[1] == "phy") {
        record->phy = value;
    } else {
        record->fol = value;
    }
    return "OK";
}

std::string cmd_update(Store &store, const std::vector<std::string> &args, Entry &entry) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    Patient *record = store_get(store, args[0]);
    if (args[1] == "name") {
        if (record == NULL) {
            return "ERR NOENT";
        }
        entry = make_entry("set", args[0], true, *record);
        record->name = args[2];
        return "OK";
    }
    if (args[1] == "age") {
        long long value = 0;
        if (!to_int(args[2], value)) {
            return "ERR ARGS";
        }
        if (!in_range(value, LOW_AGE, HIGH_AGE)) {
            return "ERR RANGE";
        }
        if (record == NULL) {
            return "ERR NOENT";
        }
        entry = make_entry("set", args[0], true, *record);
        record->age = value;
        return "OK";
    }
    if (args[1] == "plan") {
        if (!valid_plan(args[2])) {
            return "ERR PLAN";
        }
        if (record == NULL) {
            return "ERR NOENT";
        }
        entry = make_entry("set", args[0], true, *record);
        record->plan = args[2];
        return "OK";
    }
    return "ERR FIELD";
}

std::string cmd_delete(Store &store, const std::vector<std::string> &args, Entry &entry) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    Patient saved;
    if (!store_remove(store, args[0], saved)) {
        return "ERR NOENT";
    }
    entry = make_entry("del", args[0], true, saved);
    return "OK";
}

std::string describe(const Patient &record) {
    std::string out = record.id + " " + record.name + " ";
    out += std::to_string(record.age) + " " + record.plan + " ";
    out += std::to_string(score_of(record));
    return out;
}
