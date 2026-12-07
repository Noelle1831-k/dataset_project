#include "app.hpp"

/* Integer aggregate analytics for budgets and descriptive statistics. */

std::vector<std::string> report(Store &store) {
    std::vector<std::string> cats = store_known_categories(store);
    std::vector<std::string> lines;
    std::ostringstream head;
    head << "REPORT " << cats.size();
    lines.push_back(head.str());
    ll total_spent = 0;
    ll total_limit = 0;
    ll over_count = 0;
    for (size_t i = 0; i < cats.size(); i += 1) {
        const std::string &cat = cats[i];
        ll seen = 0;
        ll spent = store_category_total(store, cat, seen);
        total_spent += spent;
        std::map<std::string, ll>::const_iterator it = store.budgets.find(cat);
        std::ostringstream row;
        if (it == store.budgets.end()) {
            row << "REPORT " << cat << " " << spent << " - - - NONE";
            lines.push_back(row.str());
            continue;
        }
        ll limit = it->second;
        total_limit += limit;
        ll remaining = limit - spent;
        ll pct = 0;
        if (limit > 0) {
            pct = (spent * 10000) / limit;
        }
        const char *state = "OK";
        if (spent > limit) {
            state = "OVER";
            over_count += 1;
        } else if (spent < limit) {
            state = "UNDER";
        }
        row << "REPORT " << cat << " " << spent << " " << limit << " " << remaining
            << " " << pct << " " << state;
        lines.push_back(row.str());
    }
    std::ostringstream tail;
    tail << "TOTAL " << total_spent << " " << total_limit << " " << over_count;
    lines.push_back(tail.str());
    return lines;
}

std::vector<std::string> stats(Store &store) {
    std::vector<Expense> rows = store_all(store);
    std::vector<ll> values;
    for (size_t i = 0; i < rows.size(); i += 1) {
        values.push_back(rows[i].amount);
    }
    std::vector<ll> sorted = rank_amounts(values);
    size_t count = sorted.size();
    ll total = 0;
    for (size_t i = 0; i < count; i += 1) {
        total += sorted[i];
    }
    ll mean = 0;
    ll median = 0;
    if (count > 0) {
        mean = total / static_cast<ll>(count);
        median = sorted[(count - 1) / 2];
    }
    ll over_count = 0;
    for (std::map<std::string, ll>::const_iterator it = store.budgets.begin();
         it != store.budgets.end(); ++it) {
        ll seen = 0;
        ll spent = store_category_total(store, it->first, seen);
        if (spent > it->second) {
            over_count += 1;
        }
    }
    ll maximum = count > 0 ? sorted[count - 1] : 0;
    ll minimum = count > 0 ? sorted[0] : 0;
    std::ostringstream out;
    out << "STATS count=" << count << " total=" << total << " mean=" << mean
        << " median=" << median << " max=" << maximum << " min=" << minimum
        << " over=" << over_count << " cats=" << store.categories.size();
    return {out.str()};
}
