#include "app.hpp"

using namespace std;

vector<string> stateLine(State &state, const vector<string> &toks) {
    need(toks, 1);
    string line = "STATE";
    line += " cash=" + to_string(state.cash);
    line += " cap=" + to_string(state.capacity);
    line += " tick=" + to_string(state.tick);
    line += " emps=" + to_string((long long)state.employees.size());
    line += " skus=" + to_string((long long)state.skus.size());
    line += " stock=" + to_string(state.stockTotal());
    line += " mkt=" + to_string(state.marketing);
    line += " level=" + to_string(state.level());
    line += " profit=" + to_string(state.profit);
    return {line};
}

void skillProfile(const State &state, ll &mean, ll &median, ll &low, ll &high, ll &stars) {
    vector<ll> values;
    vector<int> ids = state.empIds();
    for (size_t i = 0; i < ids.size(); i++) {
        const Employee *rec = state.findEmp(ids[i]);
        if (rec == NULL) {
            continue;
        }
        values.push_back(rec->skill);
    }
    mean = 0;
    median = 0;
    low = 0;
    high = 0;
    stars = 0;
    if (values.empty()) {
        return;
    }
    sort(values.begin(), values.end());
    ll total = 0;
    for (size_t i = 0; i < values.size(); i++) {
        total += values[i];
        if (values[i] >= 90) {
            stars += 1;
        }
    }
    mean = total / (ll)values.size();
    median = values[(values.size() - 1) / 2];
    low = values[0];
    high = values[values.size() - 1];
}

vector<string> statsLine(State &state, const vector<string> &toks) {
    need(toks, 1);
    ll mean = 0;
    ll median = 0;
    ll low = 0;
    ll high = 0;
    ll stars = 0;
    skillProfile(state, mean, median, low, high, stars);
    ll stock = state.stockTotal();
    ll basis = state.basisTotal();
    ll util = 0;
    if (state.capacity > 0) {
        util = stock * 100 / state.capacity;
    }
    string line = "STATS";
    line += " cash=" + to_string(state.cash);
    line += " revenue=" + to_string(state.revenue);
    line += " profit=" + to_string(state.profit);
    line += " payroll=" + to_string(state.payroll());
    line += " emps=" + to_string((long long)state.employees.size());
    line += " skus=" + to_string((long long)state.skus.size());
    line += " stock=" + to_string(stock);
    line += " basis=" + to_string(basis);
    line += " avg_skill=" + to_string(mean);
    line += " median_skill=" + to_string(median);
    line += " min_skill=" + to_string(low);
    line += " max_skill=" + to_string(high);
    line += " stars=" + to_string(stars);
    line += " util=" + to_string(util);
    line += " mkt=" + to_string(state.marketing);
    line += " level=" + to_string(state.level());
    line += " tick=" + to_string(state.tick);
    return {line};
}
