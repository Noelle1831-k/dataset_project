#include "app.hpp"

using namespace std;

struct SeedRow {
    const char *name;
    const char *dim;
    long long factor;
    long long offset;
};

static const SeedRow SEEDS[15] = {
    {"metre", "length", 10000LL, 0LL},
    {"kilometre", "length", 10000000LL, 0LL},
    {"centimetre", "length", 100LL, 0LL},
    {"inch", "length", 2540LL, 0LL},
    {"foot", "length", 3048LL, 0LL},
    {"gram", "mass", 10000LL, 0LL},
    {"kilogram", "mass", 10000000LL, 0LL},
    {"pound", "mass", 45360LL, 0LL},
    {"litre", "volume", 10000LL, 0LL},
    {"gallon", "volume", 37850LL, 0LL},
    {"celsius", "temp", 10000LL, 0LL},
    {"fahrenheit", "temp", 5556LL, 0LL},
    {"second", "time", 10000LL, 0LL},
    {"minute", "time", 600000LL, 0LL},
    {"hour", "time", 36000000LL, 0LL},
};

Store::Store() {
    this->seed();
}

void Store::seed() {
    for (int i = 0; i < 15; i += 1) {
        this->insert(SEEDS[i].name, SEEDS[i].dim, SEEDS[i].factor, SEEDS[i].offset, true);
    }
}

Unit *Store::get(const string &name) {
    for (size_t i = 0; i < this->units.size(); i += 1) {
        if (this->units[i].name == name) {
            return &this->units[i];
        }
    }
    return NULL;
}

bool Store::exists(const string &name) {
    return this->get(name) != NULL;
}

bool Store::isBuiltin(const string &name) {
    Unit *rec = this->get(name);
    if (rec == NULL) {
        return false;
    }
    return rec->builtin;
}

void Store::insert(const string &name, const string &dim, long long factor,
                   long long offset, bool builtin) {
    Unit rec;
    rec.name = name;
    rec.dim = dim;
    rec.factor = factor;
    rec.offset = offset;
    rec.builtin = builtin;
    this->units.push_back(rec);
}

bool Store::remove(const string &name, Unit *removed) {
    for (size_t i = 0; i < this->units.size(); i += 1) {
        if (this->units[i].name == name) {
            if (removed != NULL) {
                *removed = this->units[i];
            }
            this->units.erase(this->units.begin() + (long)i);
            return true;
        }
    }
    return false;
}

vector<Unit> Store::allUnits() {
    vector<Unit> result;
    for (size_t i = 0; i < this->units.size(); i += 1) {
        result.push_back(this->units[i]);
    }
    return result;
}

vector<Unit> Store::dimUnits(const string &dim) {
    vector<Unit> result;
    for (size_t i = 0; i < this->units.size(); i += 1) {
        if (this->units[i].dim == dim) {
            result.push_back(this->units[i]);
        }
    }
    return result;
}

int Store::dimCount() {
    map<string, bool> seen;
    int total = 0;
    for (size_t i = 0; i < this->units.size(); i += 1) {
        if (seen.find(this->units[i].dim) == seen.end()) {
            seen[this->units[i].dim] = true;
            total += 1;
        }
    }
    return total;
}
