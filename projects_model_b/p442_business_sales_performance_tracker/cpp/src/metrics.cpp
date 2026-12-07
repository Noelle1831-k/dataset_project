#include "common.hpp"
using namespace std;
using namespace engine;

string engine::met_report(const Registry& registry, const string& rep) {
    const vector<Sale> sales = registry.for_rep(rep);
    i64 goal = 0;
    const bool has_goal = reg_target(registry, rep, goal);
    if (sales.empty() && !has_goal) return "ERR EMPTY";
    vector<i64> amounts;
    i64 revenue = 0;
    size_t open = 0;
    for (const Sale& sale : sales) {
        if (sale.closed) {
            revenue += sale.amount;
            amounts.push_back(sale.amount);
        } else {
            open += 1;
        }
    }
    const size_t closed = amounts.size();
    const i64 average = closed == 0 ? 0 : revenue / static_cast<i64>(closed);
    const i64 median = dom_median(amounts);
    const i64 bps = has_goal ? revenue * 10000 / goal : 0;
    const string bps_text = has_goal ? to_string(bps) : "-";
    const string goal_text = has_goal ? to_string(goal) : "-";
    const string status = !has_goal ? "NO_GOAL" : (bps >= 10000 ? "ON_TRACK" : "BEHIND");
    return "REPORT rep=" + rep + " deals=" + to_string(sales.size()) +
           " open=" + to_string(open) + " closed=" + to_string(closed) +
           " revenue=" + to_string(revenue) + " avg=" + to_string(average) +
           " median=" + to_string(median) + " goal=" + goal_text +
           " bps=" + bps_text + " status=" + status;
}

string engine::met_board(const Registry& registry, size_t rank, const BoardRow& row) {
    i64 goal = 0;
    const bool has_goal = reg_target(registry, row.rep, goal);
    const i64 bps = has_goal ? row.revenue * 10000 / goal : 0;
    const string goal_text = has_goal ? to_string(goal) : "-";
    const string bps_text = has_goal ? to_string(bps) : "-";
    return "BOARD rank=" + to_string(rank) + " rep=" + row.rep +
           " revenue=" + to_string(row.revenue) + " deals=" + to_string(row.deals) +
           " goal=" + goal_text + " bps=" + bps_text;
}
