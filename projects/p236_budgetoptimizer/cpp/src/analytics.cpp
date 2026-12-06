#include "app.hpp"

std::map<std::string, long long> aggregate(const std::vector<Entry> &expenses) {
    std::map<std::string, long long> totals;
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        const Entry &entry = expenses[i];
        totals[entry.cat] += entry.cents;
    }
    return totals;
}

std::string pct(long long part, long long whole) {
    if (whole == 0) {
        return "0.00";
    }
    long long scale = whole < 0 ? -whole : whole;
    long long mag = part < 0 ? -part : part;
    __int128 num = static_cast<__int128>(mag) * 10000;
    __int128 twice = static_cast<__int128>(scale) * 2;
    __int128 q = (2 * num + scale) / twice;
    long long units = static_cast<long long>(q / 100);
    long long frac = static_cast<long long>(q % 100);
    std::string out = std::to_string(units) + ".";
    if (frac < 10) {
        out += "0";
    }
    out += std::to_string(frac);
    return out;
}

std::string fmt2(double value) {
    if (std::fabs(value) < 1e-9) {
        value = 0.0;
    }
    char buf[128];
    std::snprintf(buf, sizeof(buf), "%.2f", value);
    return std::string(buf);
}

std::string report(State &state) {
    std::map<std::string, long long> spans = aggregate(collect_expenses(state));
    std::vector<std::string> keys;
    for (std::map<std::string, long long>::iterator it = spans.begin();
         it != spans.end(); ++it) {
        keys.push_back(it->first);
    }
    std::sort(keys.begin(), keys.end(), [&spans](const std::string &a, const std::string &b) {
        if (spans[a] != spans[b]) {
            return spans[a] > spans[b];
        }
        return a < b;
    });
    std::string out;
    for (std::size_t i = 0; i < keys.size(); ++i) {
        const std::string &cat = keys[i];
        long long spent = spans[cat];
        long long goal = state.goals.count(cat) ? state.goals[cat] : 0;
        std::string ratio = "-";
        std::string status = "NONE";
        if (goal > 0) {
            ratio = pct(spent, goal);
            if (spent > goal) {
                status = "OVER";
            } else if (spent == goal) {
                status = "MET";
            } else {
                status = "UNDER";
            }
        }
        if (!out.empty()) {
            out += "\n";
        }
        out += "R " + cat + " " + std::to_string(spent) + " " +
               std::to_string(goal) + " " + ratio + " " + status;
    }
    long long inc = income_total(state);
    long long spent = expense_total(state);
    long long bal = inc - spent;
    if (!out.empty()) {
        out += "\n";
    }
    out += "BAL " + std::to_string(inc) + " " + std::to_string(spent) + " " +
           std::to_string(bal) + " " + pct(bal, inc);
    return out;
}

std::string suggest(State &state, const std::vector<std::string> &toks) {
    long long n = 0;
    if (!to_cents(toks[1], n)) {
        return ERR_SYNTAX;
    }
    if (n <= 0) {
        return ERR_DOMAIN;
    }
    std::map<std::string, long long> spans = aggregate(collect_expenses(state));
    long long total = 0;
    for (std::map<std::string, long long>::iterator it = spans.begin();
         it != spans.end(); ++it) {
        total += it->second;
    }
    std::vector<std::pair<std::string, long long> > items = top_categories(spans, n);
    std::string out = "SUG " + std::to_string(items.size());
    for (std::size_t i = 0; i < items.size(); ++i) {
        out += "\n" + items[i].first + " " + std::to_string(items[i].second) + " " +
               pct(items[i].second, total);
    }
    return out;
}

std::string stats(State &state) {
    long long total = 0;
    long long minimum = 0;
    long long maximum = 0;
    std::size_t count = state.entries.size();
    if (count > 0) {
        std::map<std::string, Entry>::iterator it = state.entries.begin();
        minimum = it->second.cents;
        maximum = it->second.cents;
        for (; it != state.entries.end(); ++it) {
            long long val = it->second.cents;
            if (val < minimum) {
                minimum = val;
            }
            if (val > maximum) {
                maximum = val;
            }
            total += val;
        }
    }
    double avg = count == 0 ? 0.0 : static_cast<double>(total) / static_cast<double>(count);
    std::set<std::string> cats;
    std::vector<Entry> expenses = collect_expenses(state);
    for (std::size_t i = 0; i < expenses.size(); ++i) {
        cats.insert(expenses[i].cat);
    }
    return "STATS inc=" + std::to_string(collect_incomes(state).size()) +
           " exp=" + std::to_string(expenses.size()) +
           " cats=" + std::to_string(cats.size()) +
           " goals=" + std::to_string(state.goals.size()) +
           " ledger=" + std::to_string(state.ledger.size()) +
           " max=" + std::to_string(maximum) +
           " min=" + std::to_string(minimum) +
           " avg=" + fmt2(avg);
}
