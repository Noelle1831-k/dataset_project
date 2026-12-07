#include "app.hpp"

#include <string>

using namespace std;

string cmd_set(Store &store, History &history, const string &name, const string &expression) {
    if (!store.contains(name) && store.size() >= MAX_VARS) {
        return "ERR CAPACITY";
    }
    long long value = 0;
    string error;
    if (!evaluate_expression(expression, store, value, error)) {
        return "ERR " + error;
    }
    history.record_set(store, name);
    store.set(name, value);
    return "OK " + name + " " + to_string(value);
}

string cmd_delete(Store &store, History &history, const string &name) {
    if (!store.contains(name)) {
        return "ERR UNKNOWN";
    }
    history.record_delete(store, name);
    store.remove(name);
    return "OK " + name;
}

string cmd_eval(Store &store, const string &expression) {
    long long value = 0;
    string error;
    if (!evaluate_expression(expression, store, value, error)) {
        return "ERR " + error;
    }
    return "RESULT " + to_string(value);
}
