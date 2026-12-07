#include "app.hpp"

using namespace std;

namespace {
Territory *lookup(Store &store, const string &ident) {
    Territory *territory = store.get(ident);
    if (territory == nullptr) {
        throw InputError("NOT_FOUND");
    }
    return territory;
}
}

string add(Store &store, History &history, const vector<string> &args) {
    requireArity(args, 5);
    string ident = requireIdentifier(args[0]);
    string region = requireIdentifier(args[1]);
    string segment = requireIdentifier(args[2]);
    string product = requireIdentifier(args[3]);
    long long quota = parseInteger(args[4], 0, MAX_MONEY);
    if (store.has(ident)) {
        throw InputError("EXISTS");
    }
    if (store.size() >= MAX_TERRITORIES) {
        throw InputError("ARG");
    }
    Territory territory(ident, region, segment, product, quota);
    if (!store.insert(territory)) {
        throw InputError("ARG");
    }
    Entry entry{};
    entry.kind = "ADD";
    entry.id = ident;
    history.push(entry);
    return "OK ADD " + ident;
}

string assign(Store &store, History &history, const vector<string> &args) {
    requireArity(args, 2);
    string ident = requireIdentifier(args[0]);
    string rep = requireIdentifier(args[1]);
    Territory *territory = lookup(store, ident);
    Entry entry{};
    entry.kind = "ASSIGN";
    entry.id = ident;
    entry.old_rep = territory->rep;
    history.push(entry);
    territory->rep = rep;
    return "OK ASSIGN " + ident + " " + rep;
}

string update(Store &store, History &history, const vector<string> &args) {
    requireArity(args, 2);
    string ident = requireIdentifier(args[0]);
    long long quota = parseInteger(args[1], 0, MAX_MONEY);
    Territory *territory = lookup(store, ident);
    Entry entry{};
    entry.kind = "UPDATE";
    entry.id = ident;
    entry.old_quota = territory->quota;
    history.push(entry);
    territory->quota = quota;
    return "OK UPDATE " + ident + " " + to_string(quota);
}

string record(Store &store, History &history, const vector<string> &args) {
    requireArity(args, 3);
    string ident = requireIdentifier(args[0]);
    long long revenue_delta = parseInteger(args[1], 0, MAX_MONEY);
    long long customer_delta = parseInteger(args[2], 0, MAX_MONEY);
    Territory *territory = lookup(store, ident);
    if (territory->revenue + revenue_delta > MAX_MONEY) {
        throw InputError("ARG");
    }
    if (territory->customers + customer_delta > MAX_MONEY) {
        throw InputError("ARG");
    }
    Entry entry{};
    entry.kind = "RECORD";
    entry.id = ident;
    entry.old_revenue = territory->revenue;
    entry.old_customers = territory->customers;
    history.push(entry);
    territory->touch(revenue_delta, customer_delta);
    return "OK RECORD " + ident + " " + to_string(territory->revenue) + " " +
           to_string(territory->customers);
}

string removeTerritory(Store &store, History &history, const vector<string> &args) {
    requireArity(args, 1);
    string ident = requireIdentifier(args[0]);
    Territory *territory = lookup(store, ident);
    Territory snapshot = *territory;
    store.erase(ident);
    Entry entry{};
    entry.kind = "DELETE";
    entry.id = ident;
    entry.has_snapshot = true;
    entry.snapshot = snapshot;
    history.push(entry);
    return "OK DELETE " + ident;
}

string undo(Store &store, History &history) {
    Entry entry{};
    if (!history.pop(entry)) {
        throw InputError("EMPTY_HISTORY");
    }
    if (entry.kind == "ADD") {
        store.erase(entry.id);
    } else if (entry.kind == "DELETE") {
        store.insert(entry.snapshot);
    } else if (entry.kind == "ASSIGN") {
        Territory *territory = store.get(entry.id);
        if (territory != nullptr) {
            territory->rep = entry.old_rep;
        }
    } else if (entry.kind == "UPDATE") {
        Territory *territory = store.get(entry.id);
        if (territory != nullptr) {
            territory->quota = entry.old_quota;
        }
    } else if (entry.kind == "RECORD") {
        Territory *territory = store.get(entry.id);
        if (territory != nullptr) {
            territory->revenue = entry.old_revenue;
            territory->customers = entry.old_customers;
        }
    }
    return "OK UNDO " + entry.kind + " " + entry.id;
}
