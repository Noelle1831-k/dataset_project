#include "app.hpp"

using namespace std;

int Store::size() const {
    return static_cast<int>(variables.size());
}

bool Store::contains(const string &name) const {
    return variables.find(name) != variables.end();
}

bool Store::get(const string &name, long long &value) const {
    map<string, long long>::const_iterator it = variables.find(name);
    if (it == variables.end()) {
        return false;
    }
    value = it->second;
    return true;
}

bool Store::set(const string &name, long long value) {
    if (variables.find(name) == variables.end() && static_cast<int>(variables.size()) >= MAX_VARS) {
        return false;
    }
    variables[name] = value;
    return true;
}

bool Store::remove(const string &name) {
    if (variables.find(name) == variables.end()) {
        return false;
    }
    variables.erase(name);
    return true;
}

vector<pair<string, long long>> Store::values() const {
    vector<pair<string, long long>> result;
    for (map<string, long long>::const_iterator it = variables.begin(); it != variables.end(); ++it) {
        result.push_back(make_pair(it->first, it->second));
    }
    return result;
}

vector<string> Store::names() const {
    vector<string> result;
    for (map<string, long long>::const_iterator it = variables.begin(); it != variables.end(); ++it) {
        result.push_back(it->first);
    }
    return result;
}

long long Store::total() const {
    long long result = 0;
    for (map<string, long long>::const_iterator it = variables.begin(); it != variables.end(); ++it) {
        result += it->second;
    }
    return result;
}

long long Store::minimum() const {
    if (variables.empty()) {
        return 0;
    }
    long long result = 0;
    bool first = true;
    for (map<string, long long>::const_iterator it = variables.begin(); it != variables.end(); ++it) {
        if (first || it->second < result) {
            result = it->second;
            first = false;
        }
    }
    return result;
}

long long Store::maximum() const {
    if (variables.empty()) {
        return 0;
    }
    long long result = 0;
    bool first = true;
    for (map<string, long long>::const_iterator it = variables.begin(); it != variables.end(); ++it) {
        if (first || it->second > result) {
            result = it->second;
            first = false;
        }
    }
    return result;
}
