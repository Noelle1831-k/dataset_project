#include "app.hpp"

int findDs(const App &app, const std::string &name) {
    int idx = 0;
    while (idx < (int)app.sets.size()) {
        if (app.sets[idx].name == name) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

int createDs(App &app, const std::string &name, int cap) {
    if ((int)app.sets.size() >= MAX_SETS) {
        return -1;
    }
    Dataset ds;
    ds.name = name;
    ds.cap = cap;
    app.sets.push_back(ds);
    return (int)app.sets.size() - 1;
}

void removeDs(App &app, int index) {
    if (index < 0 || index >= (int)app.sets.size()) {
        return;
    }
    app.sets.erase(app.sets.begin() + index);
}

bool insertAt(Dataset &ds, int index, long long value) {
    int n = (int)ds.values.size();
    if (index < 0 || index > n) {
        return false;
    }
    ds.values.push_back(value);
    int i = n;
    while (i > index) {
        ds.values[i] = ds.values[i - 1];
        i -= 1;
    }
    ds.values[index] = value;
    return true;
}

bool removeAt(Dataset &ds, int index, long long &out) {
    int n = (int)ds.values.size();
    if (index < 0 || index >= n) {
        return false;
    }
    out = ds.values[index];
    int i = index;
    while (i < n - 1) {
        ds.values[i] = ds.values[i + 1];
        i += 1;
    }
    ds.values.pop_back();
    return true;
}

bool setAt(Dataset &ds, int index, long long value, long long &out) {
    if (index < 0 || index >= (int)ds.values.size()) {
        return false;
    }
    out = ds.values[index];
    ds.values[index] = value;
    return true;
}
