#include "app.hpp"

string applyAdd(Store &store, History &history, const Trip &trip) {
    if (store.has(trip.id)) {
        return "ERR DUP";
    }
    store.add(trip);
    history.push("ADD", trip);
    return "";
}

string applyUpdate(Store &store, History &history, const string &id,
                   const string &field, const string &textValue, long long numValue) {
    Trip *current = store.get(id);
    if (current == nullptr) {
        return "ERR NOTFOUND";
    }
    Trip snapshot = *current;
    history.push("RESTORE", snapshot);
    Trip updated = snapshot;
    if (field == "dest") {
        updated.dest = textValue;
    } else if (field == "year") {
        updated.year = static_cast<int>(numValue);
    } else if (field == "days") {
        updated.days = static_cast<int>(numValue);
    } else if (field == "rating") {
        updated.rating = static_cast<int>(numValue);
    } else {
        updated.cost = static_cast<int>(numValue);
    }
    store.put(updated);
    return "";
}

string applyDelete(Store &store, History &history, const string &id) {
    Trip *current = store.get(id);
    if (current == nullptr) {
        return "ERR NOTFOUND";
    }
    Trip snapshot = *current;
    history.push("RESTORE", snapshot);
    store.remove(id);
    return "";
}

string routeUpdate(Store &store, History &history, const vector<string> &argv) {
    if (argv.size() != 3) {
        return "ERR SYNTAX";
    }
    string textValue;
    long long numValue = 0;
    string error = validateField(argv[1], argv[2], textValue, numValue);
    if (!error.empty()) {
        return error;
    }
    return applyUpdate(store, history, argv[0], argv[1], textValue, numValue);
}

string routeDelete(Store &store, History &history, const vector<string> &argv) {
    if (argv.size() != 1) {
        return "ERR SYNTAX";
    }
    if (!validName(argv[0], 16)) {
        return "ERR NOTFOUND";
    }
    return applyDelete(store, history, argv[0]);
}
