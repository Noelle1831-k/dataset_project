#include "app.hpp"

using namespace std;

vector<string> hire(State &state, const vector<string> &toks) {
    need(toks, 5);
    int empId = (int)inRange(argInt(toks, 1), 1, 999999);
    string name = nameArg(toks[2]);
    ll skill = inRange(argInt(toks, 3), 0, 100);
    ll salary = inRange(argInt(toks, 4), 0, SALARY_CAP);
    if (state.findEmp(empId) != NULL) {
        throw Err("DUPLICATE");
    }
    if (state.employees.size() >= MAX_EMPLOYEES) {
        throw Err("LIMIT");
    }
    Employee fresh;
    fresh.id = empId;
    fresh.name = name;
    fresh.skill = skill;
    fresh.salary = salary;
    state.employees.push_back(fresh);
    return {"OK HIRE " + to_string(empId)};
}

vector<string> fire(State &state, const vector<string> &toks) {
    need(toks, 2);
    int empId = (int)argInt(toks, 1);
    size_t i = 0;
    bool found = false;
    while (i < state.employees.size()) {
        if (state.employees[i].id == empId) {
            state.employees.erase(state.employees.begin() + (long)i);
            found = true;
            break;
        }
        i += 1;
    }
    if (!found) {
        throw Err("NOT_FOUND");
    }
    return {"OK FIRE " + to_string(empId)};
}

vector<string> payraise(State &state, const vector<string> &toks) {
    need(toks, 3);
    int empId = (int)argInt(toks, 1);
    ll pct = inRange(argInt(toks, 2), 0, 100);
    Employee *rec = state.findEmp(empId);
    if (rec == NULL) {
        throw Err("NOT_FOUND");
    }
    ll updated = rec->salary * (100 + pct) / 100;
    if (updated > SALARY_CAP) {
        throw Err("DOMAIN");
    }
    rec->salary = updated;
    return {"OK RAISE " + to_string(empId) + " " + to_string(updated)};
}

vector<string> buy(State &state, const vector<string> &toks) {
    need(toks, 4);
    string sku = skuArg(toks[1]);
    ll qty = inRange(argInt(toks, 2), 1, QTY_CAP);
    ll unit = inRange(argInt(toks, 3), 0, PRICE_CAP);
    ll total = qty * unit;
    if (total > state.cash) {
        throw Err("FUNDS");
    }
    if (state.stockTotal() + qty > state.capacity) {
        throw Err("CAPACITY");
    }
    SkuRec *rec = state.findSku(sku);
    if (rec == NULL) {
        if (state.skus.size() >= MAX_SKUS) {
            throw Err("LIMIT");
        }
        SkuRec fresh;
        fresh.sku = sku;
        fresh.qty = 0;
        fresh.price = 0;
        fresh.basis = 0;
        state.skus.push_back(fresh);
        rec = &state.skus.back();
    }
    rec->qty += qty;
    rec->basis += total;
    state.cash -= total;
    return {"OK BUY " + sku + " " + to_string(qty) + " " + to_string(total)};
}

vector<string> price(State &state, const vector<string> &toks) {
    need(toks, 3);
    string sku = skuArg(toks[1]);
    ll amount = inRange(argInt(toks, 2), 0, PRICE_CAP);
    SkuRec *rec = state.findSku(sku);
    if (rec == NULL) {
        throw Err("NOT_FOUND");
    }
    rec->price = amount;
    return {"OK PRICE " + sku + " " + to_string(amount)};
}

vector<string> sell(State &state, const vector<string> &toks) {
    need(toks, 3);
    string sku = skuArg(toks[1]);
    ll qty = inRange(argInt(toks, 2), 1, QTY_CAP);
    SkuRec *rec = state.findSku(sku);
    if (rec == NULL) {
        throw Err("NOT_FOUND");
    }
    ll before = rec->qty;
    if (before < qty) {
        throw Err("STOCK");
    }
    ll revenue = qty * rec->price;
    ll removed = rec->basis * qty / before;
    rec->basis -= removed;
    rec->qty = before - qty;
    if (rec->qty == 0) {
        rec->basis = 0;
    }
    state.cash += revenue;
    state.revenue += revenue;
    state.profit += revenue - removed;
    return {"OK SELL " + sku + " " + to_string(qty) + " " + to_string(revenue)};
}

vector<string> market(State &state, const vector<string> &toks) {
    need(toks, 2);
    ll budget = inRange(argInt(toks, 1), 0, PRICE_CAP);
    if (budget > state.cash) {
        throw Err("FUNDS");
    }
    state.cash -= budget;
    state.marketing += budget;
    return {"OK MARKET " + to_string(budget) + " " + to_string(state.level())};
}

vector<string> step(State &state, const vector<string> &toks) {
    need(toks, 2);
    ll ticks = inRange(argInt(toks, 1), 1, STEP_CAP);
    ll salaries = state.payroll();
    if (salaries * ticks > state.cash) {
        throw Err("FUNDS");
    }
    ll revenue = 0;
    ll i = 0;
    while (i < ticks) {
        state.cash -= salaries;
        state.tick += 1;
        state.marketing = state.marketing * 9 / 10;
        ll level = state.level();
        vector<string> keys = state.skuKeys();
        for (size_t k = 0; k < keys.size(); k++) {
            SkuRec *rec = state.findSku(keys[k]);
            if (rec->qty <= 0 || rec->price <= 0) {
                continue;
            }
            ll demand = 1 + level;
            if (demand > rec->qty) {
                demand = rec->qty;
            }
            ll money = demand * rec->price;
            ll removed = rec->basis * demand / rec->qty;
            rec->basis -= removed;
            rec->qty -= demand;
            if (rec->qty == 0) {
                rec->basis = 0;
            }
            state.cash += money;
            state.revenue += money;
            state.profit += money - removed;
            revenue += money;
        }
        i += 1;
    }
    return {"OK STEP " + to_string(ticks) + " " + to_string(state.tick) + " " +
            to_string(state.cash) + " " + to_string(revenue)};
}
