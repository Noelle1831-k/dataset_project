#include "app.hpp"

using namespace std;

string add_entry(Store &store, const string &ident, const string &kind, int amount, int day, const string &category, Record &record) {
    if (find_row(store, ident) != nullptr) {
        return "DUP";
    }
    if (!has_room(store)) {
        return "CAPACITY";
    }
    Entry entry;
    entry.id = ident;
    entry.kind = kind;
    entry.amount = amount;
    entry.day = day;
    entry.category = category;
    put_row(store, entry);
    record = Record{};
    record.op = "ADD";
    record.id = ident;
    record.has_prev = false;
    return "OK";
}

string update_entry(Store &store, const string &ident, int amount, int day, const string &category, Record &record) {
    Entry *old = find_row(store, ident);
    if (old == nullptr) {
        return "NOTFOUND";
    }
    record = Record{};
    record.op = "UPDATE";
    record.id = ident;
    record.prev = old->clone();
    record.has_prev = true;
    old->amount = amount;
    old->day = day;
    old->category = category;
    return "OK";
}

string delete_entry(Store &store, const string &ident, Record &record) {
    Entry old;
    if (!drop_row(store, ident, old)) {
        return "NOTFOUND";
    }
    record = Record{};
    record.op = "DELETE";
    record.id = ident;
    record.prev = old;
    record.has_prev = true;
    return "OK";
}
