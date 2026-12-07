#include "app.hpp"

using namespace std;

State::State()
    : initialized(false),
      cash(0),
      capacity(0),
      tick(0),
      marketing(0),
      profit(0),
      revenue(0) {}

void State::reset(ll startCash, ll cap) {
    initialized = true;
    cash = startCash;
    capacity = cap;
    tick = 0;
    marketing = 0;
    profit = 0;
    revenue = 0;
    employees.clear();
    skus.clear();
}

ll State::level() const {
    ll tier = marketing / MARKET_UNIT;
    if (tier > LEVEL_CAP) {
        return LEVEL_CAP;
    }
    return tier;
}

ll State::stockTotal() const {
    ll total = 0;
    for (size_t i = 0; i < skus.size(); i++) {
        total += skus[i].qty;
    }
    return total;
}

ll State::basisTotal() const {
    ll total = 0;
    for (size_t i = 0; i < skus.size(); i++) {
        total += skus[i].basis;
    }
    return total;
}

ll State::payroll() const {
    ll total = 0;
    for (size_t i = 0; i < employees.size(); i++) {
        total += employees[i].salary;
    }
    return total;
}

Employee *State::findEmp(int empId) {
    for (size_t i = 0; i < employees.size(); i++) {
        if (employees[i].id == empId) {
            return &employees[i];
        }
    }
    return NULL;
}

const Employee *State::findEmp(int empId) const {
    for (size_t i = 0; i < employees.size(); i++) {
        if (employees[i].id == empId) {
            return &employees[i];
        }
    }
    return NULL;
}

SkuRec *State::findSku(const string &key) {
    for (size_t i = 0; i < skus.size(); i++) {
        if (skus[i].sku == key) {
            return &skus[i];
        }
    }
    return NULL;
}

const SkuRec *State::findSku(const string &key) const {
    for (size_t i = 0; i < skus.size(); i++) {
        if (skus[i].sku == key) {
            return &skus[i];
        }
    }
    return NULL;
}

vector<string> State::skuKeys() const {
    vector<string> keys;
    for (size_t i = 0; i < skus.size(); i++) {
        keys.push_back(skus[i].sku);
    }
    sort(keys.begin(), keys.end());
    return keys;
}

vector<int> State::empIds() const {
    vector<int> ids;
    for (size_t i = 0; i < employees.size(); i++) {
        ids.push_back(employees[i].id);
    }
    sort(ids.begin(), ids.end());
    return ids;
}
