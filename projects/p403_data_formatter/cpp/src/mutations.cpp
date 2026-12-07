#include "app.hpp"

#include <set>

using namespace std;

static bool readFields(const vector<string> &args, Record &record, string &error) {
    if (args.size() != 5) {
        error = "ERR ARGS";
        return false;
    }
    int id = 0;
    int score = 0;
    int active = 0;
    if (!parseId(args[0], id) || !parseScore(args[2], score) || !parseActive(args[4], active)) {
        error = "ERR VALUE";
        return false;
    }
    if (!isWord(args[1]) || !isWord(args[3])) {
        error = "ERR VALUE";
        return false;
    }
    record = Record{id, args[1], score, args[3], active};
    return true;
}

string addRecord(Store &store, History &history, const vector<string> &args) {
    Record record{};
    string error;
    if (!readFields(args, record, error)) {
        return error;
    }
    if (store.find(record.id) != nullptr) {
        return "ERR DUP";
    }
    history.record(store);
    store.add(record);
    return "OK ADD " + to_string(record.id);
}

string updateRecord(Store &store, History &history, const vector<string> &args) {
    Record record{};
    string error;
    if (!readFields(args, record, error)) {
        return error;
    }
    if (store.find(record.id) == nullptr) {
        return "ERR NOTFOUND";
    }
    history.record(store);
    store.add(record);
    return "OK UPDATE " + to_string(record.id);
}

string deleteRecord(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int id = 0;
    if (!parseId(args[0], id)) {
        return "ERR VALUE";
    }
    if (store.find(id) == nullptr) {
        return "ERR NOTFOUND";
    }
    history.record(store);
    store.remove(id);
    return "OK DELETE " + to_string(id);
}

static string upperWord(const string &text) {
    string out = text;
    for (char &ch : out) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    return out;
}

string formatData(Store &store, History &history, const vector<string> &args) {
    if (args.empty()) {
        return "ERR ARGS";
    }
    const string &rule = args[0];
    if (rule == "DEDUP") {
        if (args.size() != 2 || (args[1] != "name" && args[1] != "city")) {
            return "ERR VALUE";
        }
        history.record(store);
        set<string> seen;
        int removed = 0;
        vector<Record> records = store.allRecords();
        for (const Record &record : records) {
            string value = args[1] == "name" ? record.name : record.city;
            if (seen.count(value) != 0) {
                store.remove(record.id);
                removed += 1;
            } else {
                seen.insert(value);
            }
        }
        return "OK FORMAT " + to_string(removed);
    }
    if (rule == "SCALE") {
        if (args.size() != 3 || args[1] != "score") {
            return "ERR VALUE";
        }
        int pct = 0;
        if (!parsePct(args[2], pct)) {
            return "ERR VALUE";
        }
        history.record(store);
        int changed = 0;
        vector<Record> records = store.allRecords();
        for (const Record &item : records) {
            Record *record = store.find(item.id);
            int value = record->score * pct / 100;
            if (value > 1000) {
                value = 1000;
            }
            if (value != record->score) {
                record->score = value;
                changed += 1;
            }
        }
        return "OK FORMAT " + to_string(changed);
    }
    if (rule == "UPPER") {
        if (args.size() != 2 || (args[1] != "name" && args[1] != "city")) {
            return "ERR VALUE";
        }
        history.record(store);
        int changed = 0;
        vector<Record> records = store.allRecords();
        for (const Record &item : records) {
            Record *record = store.find(item.id);
            string value = upperWord(args[1] == "name" ? record->name : record->city);
            if (args[1] == "name") {
                if (value != record->name) {
                    record->name = value;
                    changed += 1;
                }
            } else if (value != record->city) {
                record->city = value;
                changed += 1;
            }
        }
        return "OK FORMAT " + to_string(changed);
    }
    return "ERR VALUE";
}
