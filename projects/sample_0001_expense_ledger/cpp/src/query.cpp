#include "app.hpp"

using namespace std;

void cmd_list_category(const LedgerStore& store, const string& cat, vector<string>& out) {
    bool found = false;
    for (const auto& exp : store.expenses) {
        if (exp.active && exp.category == cat) {
            out.push_back("ITEM " + to_string(exp.id) + " " + to_string(exp.cents) + " " + exp.label);
            found = true;
        }
    }
    if (!found) {
        out.push_back("EMPTY");
    }
}

void cmd_query_range(const LedgerStore& store, ll lo, ll hi, vector<string>& out) {
    ll count = 0;
    ll total = 0;
    ll lo_seen = 0;
    ll hi_seen = 0;
    for (const auto& exp : store.expenses) {
        if (!exp.active) {
            continue;
        }
        if (exp.cents >= lo && exp.cents <= hi) {
            if (count == 0) {
                lo_seen = exp.cents;
                hi_seen = exp.cents;
            } else {
                if (exp.cents < lo_seen) {
                    lo_seen = exp.cents;
                }
                if (exp.cents > hi_seen) {
                    hi_seen = exp.cents;
                }
            }
            count += 1;
            total += exp.cents;
        }
    }
    out.push_back(
        "RANGE " + to_string(count) + " " + to_string(total) + " " +
        to_string(lo_seen) + " " + to_string(hi_seen)
    );
}
