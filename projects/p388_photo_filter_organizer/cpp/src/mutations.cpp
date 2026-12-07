#include "app.hpp"

using namespace std;

string add_command(Store &store, History &history,
                   const vector<string> &args) {
    if (args.size() != 5 && args.size() != 6) {
        return "ERR ARGS";
    }
    int fid = 0;
    if (!parse_int_strict(args[0], fid)) {
        return "ERR NUM";
    }
    if (fid <= 0) {
        return "ERR RANGE";
    }
    const string &name = args[1];
    const string &category = args[2];
    if (!valid_token(name, 32) || !valid_token(category, 24)) {
        return "ERR TOKEN";
    }
    vector<string> tags;
    string error;
    if (!parse_tags(args[3], tags, error)) {
        return error;
    }
    int strength = 0;
    if (!parse_int_strict(args[4], strength)) {
        return "ERR NUM";
    }
    if (!within_range(strength, 0, 100)) {
        return "ERR RANGE";
    }
    int favorite = 0;
    if (args.size() == 6) {
        if (!parse_int_strict(args[5], favorite)) {
            return "ERR NUM";
        }
        if (favorite != 0 && favorite != 1) {
            return "ERR RANGE";
        }
    }
    if (find_filter(store, fid) != nullptr) {
        return "ERR DUP_ID";
    }
    if (store_count(store) >= 200) {
        return "ERR CAPACITY";
    }
    history_push(history, store);
    Filter record;
    record.id = fid;
    record.name = name;
    record.category = category;
    record.tags = tags;
    record.strength = strength;
    record.favorite = favorite;
    add_filter(store, record);
    return "OK ADD " + to_string(fid);
}

string update_command(Store &store, History &history,
                      const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    int fid = 0;
    if (!parse_int_strict(args[0], fid)) {
        return "ERR NUM";
    }
    if (fid <= 0) {
        return "ERR RANGE";
    }
    Filter *item = find_filter(store, fid);
    if (item == nullptr) {
        return "ERR NOT_FOUND";
    }
    const string &field = args[1];
    const string &value = args[2];
    string new_text;
    vector<string> new_tags;
    int new_number = 0;
    if (field == "name" || field == "category") {
        size_t limit = field == "name" ? 32 : 24;
        if (!valid_token(value, limit)) {
            return "ERR TOKEN";
        }
        new_text = value;
    } else if (field == "tags") {
        string error;
        if (!parse_tags(value, new_tags, error)) {
            return error;
        }
    } else if (field == "strength") {
        if (!parse_int_strict(value, new_number)) {
            return "ERR NUM";
        }
        if (!within_range(new_number, 0, 100)) {
            return "ERR RANGE";
        }
    } else if (field == "favorite") {
        if (!parse_int_strict(value, new_number)) {
            return "ERR NUM";
        }
        if (new_number != 0 && new_number != 1) {
            return "ERR RANGE";
        }
    } else {
        return "ERR FIELD";
    }
    history_push(history, store);
    if (field == "name") {
        item->name = new_text;
    } else if (field == "category") {
        item->category = new_text;
    } else if (field == "tags") {
        item->tags = new_tags;
    } else if (field == "strength") {
        item->strength = new_number;
    } else {
        item->favorite = new_number;
    }
    return "OK UPDATE " + to_string(fid) + " " + field;
}

string delete_command(Store &store, History &history,
                      const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int fid = 0;
    if (!parse_int_strict(args[0], fid)) {
        return "ERR NUM";
    }
    if (fid <= 0) {
        return "ERR RANGE";
    }
    if (find_filter(store, fid) == nullptr) {
        return "ERR NOT_FOUND";
    }
    history_push(history, store);
    remove_filter(store, fid);
    return "OK DELETE " + to_string(fid);
}

string batch_command(Store &store, History &history,
                     const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const string &category = args[0];
    if (category != "*" && !valid_token(category, 24)) {
        return "ERR TOKEN";
    }
    int delta = 0;
    if (!parse_int_strict(args[1], delta)) {
        return "ERR NUM";
    }
    if (!within_range(delta, -100, 100)) {
        return "ERR RANGE";
    }
    int affected = 0;
    for (const Filter &item : store.items) {
        if (category == "*" || item.category == category) {
            affected += 1;
        }
    }
    if (affected == 0) {
        return "OK BATCH 0";
    }
    history_push(history, store);
    for (Filter &item : store.items) {
        if (category != "*" && item.category != category) {
            continue;
        }
        int value = item.strength + delta;
        if (value < 0) {
            value = 0;
        } else if (value > 100) {
            value = 100;
        }
        item.strength = value;
    }
    return "OK BATCH " + to_string(affected);
}
