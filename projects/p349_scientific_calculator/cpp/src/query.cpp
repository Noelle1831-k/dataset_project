#include "app.hpp"

#include <string>

using namespace std;

bool query_value(const Store &store, const string &name, long long &value) {
    if (!store.contains(name)) {
        return false;
    }
    long long found = 0;
    if (!store.get(name, found)) {
        return false;
    }
    value = found;
    return true;
}

string cmd_get(Store &store, const string &name) {
    long long value = 0;
    if (!query_value(store, name, value)) {
        return "ERR UNKNOWN";
    }
    return "VALUE " + name + " " + to_string(value);
}

int query_count(const Store &store) {
    int count = 0;
    vector<string> names = store.names();
    for (size_t i = 0; i < names.size(); i += 1) {
        if (store.contains(names[i])) {
            count += 1;
        }
    }
    return count;
}
