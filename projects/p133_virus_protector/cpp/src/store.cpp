#include "app.hpp"

using namespace std;

bool Store::contains(const string &ident) const {
    for (size_t i = 0; i < records.size(); i += 1) {
        if (records[i].ident == ident) {
            return true;
        }
    }
    return false;
}

Threat *Store::find(const string &ident) {
    for (size_t i = 0; i < records.size(); i += 1) {
        if (records[i].ident == ident) {
            return &records[i];
        }
    }
    return nullptr;
}

void Store::add(const string &ident, const string &name, int severity, long long size) {
    Threat threat;
    threat.ident = ident;
    threat.name = name;
    threat.severity = severity;
    threat.size = size;
    threat.status = STATUS_DETECTED;
    records.push_back(threat);
}

void Store::drop(const string &ident) {
    for (size_t i = 0; i < records.size(); i += 1) {
        if (records[i].ident == ident) {
            records.erase(records.begin() + static_cast<long>(i));
            return;
        }
    }
}

void Store::restore(const Threat &threat) {
    for (size_t i = 0; i < records.size(); i += 1) {
        if (records[i].ident == threat.ident) {
            records[i] = threat;
            return;
        }
    }
    records.push_back(threat);
}

long long Store::total() const {
    return static_cast<long long>(records.size());
}
