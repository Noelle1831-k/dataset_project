#include "app.hpp"

using namespace std;

static string empLine(const Employee &rec) {
    return "EMP " + to_string(rec.id) + " " + rec.name + " " + to_string(rec.skill) +
           " " + to_string(rec.salary);
}

static vector<string> listEmployees(State &state) {
    vector<string> out;
    vector<int> ids = state.empIds();
    for (size_t i = 0; i < ids.size(); i++) {
        const Employee *rec = state.findEmp(ids[i]);
        if (rec == NULL) {
            continue;
        }
        out.push_back(empLine(*rec));
    }
    out.push_back("END " + to_string((long long)out.size()));
    return out;
}

static vector<string> listInventory(State &state) {
    vector<string> out;
    vector<string> keys = state.skuKeys();
    for (size_t i = 0; i < keys.size(); i++) {
        const SkuRec *rec = state.findSku(keys[i]);
        if (rec == NULL) {
            continue;
        }
        ll avg = 0;
        if (rec->qty > 0) {
            avg = rec->basis / rec->qty;
        }
        out.push_back("INV " + keys[i] + " " + to_string(rec->qty) + " " +
                      to_string(rec->price) + " " + to_string(avg));
    }
    out.push_back("END " + to_string((long long)out.size()));
    return out;
}

static vector<string> showSku(State &state, const vector<string> &toks) {
    string key = skuArg(toks[2]);
    const SkuRec *rec = state.findSku(key);
    if (rec == NULL) {
        throw Err("NOT_FOUND");
    }
    ll avg = 0;
    if (rec->qty > 0) {
        avg = rec->basis / rec->qty;
    }
    return {"SKU " + key + " " + to_string(rec->qty) + " " + to_string(rec->price) +
            " " + to_string(avg) + " " + to_string(rec->basis)};
}

static vector<string> strongEmployees(State &state, const vector<string> &toks) {
    ll floor = inRange(argInt(toks, 2), 0, 100);
    vector<const Employee *> rows;
    vector<int> ids = state.empIds();
    for (size_t i = 0; i < ids.size(); i++) {
        const Employee *rec = state.findEmp(ids[i]);
        if (rec == NULL || rec->skill < floor) {
            continue;
        }
        rows.push_back(rec);
    }
    sort(rows.begin(), rows.end(), [](const Employee *left, const Employee *right) {
        if (left->skill != right->skill) {
            return left->skill > right->skill;
        }
        return left->id < right->id;
    });
    vector<string> out;
    for (size_t i = 0; i < rows.size(); i++) {
        out.push_back(empLine(*rows[i]));
    }
    out.push_back("END " + to_string((long long)out.size()));
    return out;
}

static vector<string> lowStock(State &state, const vector<string> &toks) {
    ll limit = inRange(argInt(toks, 2), 0, 100000);
    vector<pair<ll, string> > rows;
    vector<string> keys = state.skuKeys();
    for (size_t i = 0; i < keys.size(); i++) {
        const SkuRec *rec = state.findSku(keys[i]);
        if (rec == NULL || rec->qty > limit) {
            continue;
        }
        rows.push_back(make_pair(rec->qty, keys[i]));
    }
    sort(rows.begin(), rows.end());
    vector<string> out;
    for (size_t i = 0; i < rows.size(); i++) {
        out.push_back("LOW " + rows[i].second + " " + to_string(rows[i].first));
    }
    out.push_back("END " + to_string((long long)out.size()));
    return out;
}

vector<string> query(State &state, const vector<string> &toks) {
    if (toks.size() < 2) {
        throw Err("SYNTAX");
    }
    string sub = toks[1];
    for (size_t i = 0; i < sub.size(); i++) {
        if (sub[i] >= 'a' && sub[i] <= 'z') {
            sub[i] = (char)(sub[i] - 32);
        }
    }
    if (sub == "EMP") {
        need(toks, 2);
        return listEmployees(state);
    }
    if (sub == "INV") {
        need(toks, 2);
        return listInventory(state);
    }
    if (sub == "SKU") {
        need(toks, 3);
        return showSku(state, toks);
    }
    if (sub == "EMPMIN") {
        need(toks, 3);
        return strongEmployees(state, toks);
    }
    if (sub == "LOWSTOCK") {
        need(toks, 3);
        return lowStock(state, toks);
    }
    throw Err("UNKNOWN");
}
