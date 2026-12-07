#include "app.hpp"

using namespace std;

static long long floor_div(long long value, long long divisor) {
    long long quotient = value / divisor;
    long long remainder = value % divisor;
    if (remainder != 0 && value < 0) {
        quotient -= 1;
    }
    return quotient;
}

long long demand_for(const GameState &state, const Sku &sku, long long reputation) {
    long long base = 12 + reputation / 4;
    long long demand = 0;
    if (sku.price <= sku.cost) {
        demand = base * 3 / 2;
    } else {
        long long markup = (sku.price - sku.cost) * 10000 / sku.cost;
        if (markup <= 5000) {
            demand = base * 3 / 2;
        } else if (markup <= 10000) {
            demand = base;
        } else if (markup <= 20000) {
            demand = base * 3 / 4;
        } else {
            demand = base / 2;
        }
    }
    long long count = staff_count(state);
    if (count == 0) {
        demand = demand / 2;
    } else {
        long long bonus = count * 3;
        if (bonus > 15) {
            bonus = 15;
        }
        demand += bonus;
    }
    if (demand < 1) {
        demand = 1;
    }
    return demand;
}

string advance(GameState &state, long long days) {
    if (!state.ready) {
        return "STATE";
    }
    if (state.cash < 0) {
        return "BANKRUPT";
    }
    if (!in_range(days, 1, MAX_DAYS)) {
        return "ARG";
    }
    for (long long d = 0; d < days; ++d) {
        long long bill = total_wages(state);
        state.wages += bill;
        state.cash -= bill;
        long long start_rep = state.reputation;
        long long fills = 0;
        long long shorts = 0;
        for (map<string, Sku>::iterator it = state.skus.begin(); it != state.skus.end(); ++it) {
            Sku &sku = it->second;
            if (sku.price <= 0 || sku.qty <= 0) {
                continue;
            }
            long long want = demand_for(state, sku, start_rep);
            long long sold = want;
            if (sold > sku.qty) {
                sold = sku.qty;
            }
            if (sold < want) {
                state.lost += want - sold;
                state.stockouts += 1;
                sku.stockouts += 1;
                shorts += 1;
            } else {
                fills += 1;
            }
            if (sold > 0) {
                long long revenue = sold * sku.price;
                sku.revenue += revenue;
                state.revenue += revenue;
                sku.cogs += sold * sku.cost;
                state.cogs += sold * sku.cost;
                sku.sold += sold;
                sku.qty -= sold;
                state.units_sold += sold;
                state.cash += revenue;
            }
        }
        state.reputation = start_rep + fills - 2 * shorts;
        if (state.reputation > 100) {
            state.reputation = 100;
        }
        if (state.reputation < 0) {
            state.reputation = 0;
        }
        state.day += 1;
        if (state.cash < 0) {
            break;
        }
    }
    return "";
}

string stats(const GameState &state) {
    long long active = 0;
    vector<long long> profits;
    for (map<string, Sku>::const_iterator it = state.skus.begin(); it != state.skus.end(); ++it) {
        const Sku &sku = it->second;
        if (sku.price > 0) {
            active += 1;
        }
        if (sku.sold > 0) {
            profits.push_back(sku.revenue - sku.cogs);
        }
    }
    long long gross = state.revenue - state.cogs;
    long long net = gross - state.wages;
    long long avg = 0;
    long long median = 0;
    if (!profits.empty()) {
        long long total = 0;
        for (std::size_t i = 0; i < profits.size(); ++i) {
            total += profits[i];
        }
        avg = floor_div(total, static_cast<long long>(profits.size()));
        sort(profits.begin(), profits.end());
        median = profits[(profits.size() - 1) / 2];
    }
    string line = "STATS skus=" + to_string(state.skus.size());
    line += " active=" + to_string(active);
    line += " sold=" + to_string(state.units_sold);
    line += " revenue=" + to_string(state.revenue);
    line += " cogs=" + to_string(state.cogs);
    line += " wages=" + to_string(state.wages);
    line += " gross=" + to_string(gross);
    line += " net=" + to_string(net);
    line += " lost=" + to_string(state.lost);
    line += " avg=" + to_string(avg);
    line += " median=" + to_string(median);
    return line;
}
