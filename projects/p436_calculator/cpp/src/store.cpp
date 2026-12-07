#include "app.hpp"

using namespace std;

Store::Store() {
    revision = 0;
}

bool Store::has(const string &name) const {
    return values.find(name) != values.end();
}

bool Store::get(const string &name, long long &out) const {
    map<string, long long>::const_iterator it = values.find(name);
    if (it == values.end()) {
        return false;
    }
    out = it->second;
    return true;
}

bool Store::put(const string &name, long long value) {
    if (!is_name(name)) {
        return false;
    }
    if (value > LIMIT || value < -LIMIT) {
        return false;
    }
    values[name] = value;
    revision += 1;
    return true;
}

bool Store::remove(const string &name) {
    map<string, long long>::iterator it = values.find(name);
    if (it == values.end()) {
        return false;
    }
    values.erase(it);
    revision += 1;
    return true;
}

int Store::count() const {
    return (int)values.size();
}

vector<pair<string, long long> > Store::items() const {
    vector<pair<string, long long> > out;
    for (map<string, long long>::const_iterator it = values.begin(); it != values.end(); ++it) {
        out.push_back(make_pair(it->first, it->second));
    }
    return out;
}
