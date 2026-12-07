#include "app.hpp"

using namespace std;

static ll scoreOf(const Employee &rec) {
    return rec.skill * rec.skill * 100 / (rec.salary + 1);
}

vector<string> rankTop(State &state, const vector<string> &toks) {
    need(toks, 2);
    ll k = inRange(argInt(toks, 1), 1, 1000);
    vector<pair<ll, const Employee *> > rows;
    vector<int> ids = state.empIds();
    for (size_t i = 0; i < ids.size(); i++) {
        const Employee *rec = state.findEmp(ids[i]);
        if (rec == NULL) {
            continue;
        }
        rows.push_back(make_pair(scoreOf(*rec), rec));
    }
    sort(rows.begin(), rows.end(), [](const pair<ll, const Employee *> &left,
                                      const pair<ll, const Employee *> &right) {
        if (left.first != right.first) {
            return left.first > right.first;
        }
        if (left.second->skill != right.second->skill) {
            return left.second->skill > right.second->skill;
        }
        if (left.second->salary != right.second->salary) {
            return left.second->salary < right.second->salary;
        }
        return left.second->id < right.second->id;
    });
    vector<string> out;
    for (size_t index = 0; index < rows.size(); index++) {
        if ((ll)index >= k) {
            break;
        }
        const Employee *rec = rows[index].second;
        out.push_back("TOP " + to_string((long long)index + 1) + " " + to_string(rec->id) +
                      " " + rec->name + " " + to_string(rows[index].first));
    }
    out.push_back("END " + to_string((long long)out.size()));
    return out;
}
