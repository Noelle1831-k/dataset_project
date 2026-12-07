#include "app.hpp"

std::vector<RepAgg> aggregate(const Ledger &ledger, int month) {
    std::vector<RepAgg> totals;
    for (std::size_t i = 0; i < ledger.sales.size(); ++i) {
        const Sale &rec = ledger.sales[i];
        if (month != 0 && rec.month != month) {
            continue;
        }
        std::size_t pos = 0;
        while (pos < totals.size() && totals[pos].rep != rec.rep) {
            pos += 1;
        }
        if (pos == totals.size()) {
            RepAgg fresh;
            fresh.rep = rec.rep;
            fresh.amount = 0;
            fresh.units = 0;
            totals.push_back(fresh);
        }
        totals[pos].amount += rec.amount;
        totals[pos].units += rec.units;
    }
    return totals;
}

static bool agg_less(const RepAgg &left, const RepAgg &right) {
    if (left.amount != right.amount) {
        return left.amount > right.amount;
    }
    if (left.units != right.units) {
        return left.units > right.units;
    }
    return left.rep < right.rep;
}

long long ratio_bp(long long achieved, long long target, bool has_target) {
    if (!has_target || target <= 0) {
        return 0;
    }
    return (achieved * 10000LL) / target;
}

std::vector<RankRow> rank_rows(const Ledger &ledger,
                               const std::vector<RepAgg> &totals, int limit) {
    std::vector<RepAgg> ordered = totals;
    std::sort(ordered.begin(), ordered.end(), agg_less);
    std::vector<RankRow> rows;
    int pos = 1;
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        if (static_cast<int>(rows.size()) >= limit) {
            break;
        }
        RankRow row;
        row.pos = pos;
        row.rep = ordered[i].rep;
        row.amount = ordered[i].amount;
        row.units = ordered[i].units;
        long long target = 0;
        bool has_target = get_goal(ledger, row.rep, target);
        row.bp = ratio_bp(row.amount, target, has_target);
        rows.push_back(row);
        pos += 1;
    }
    return rows;
}

std::string format_rank(const RankRow &row) {
    std::string out = "RANK " + std::to_string(row.pos) + " " + row.rep;
    out += " " + std::to_string(row.amount);
    out += " " + std::to_string(row.units);
    out += " " + std::to_string(row.bp);
    return out;
}

std::string run_rank(const Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 2) {
        return "ERR SYNTAX";
    }
    int month = 0;
    std::string code = check_month(tokens[1], true, month);
    if (code != "OK") {
        return code;
    }
    long long limit_value = 0;
    code = check_amount(tokens[2], 100, limit_value);
    if (code != "OK") {
        return code;
    }
    int limit = static_cast<int>(limit_value);
    if (limit < 1) {
        return "ERR RANGE";
    }
    std::vector<RepAgg> totals = aggregate(ledger, month);
    std::vector<RankRow> rows = rank_rows(ledger, totals, limit);
    if (rows.empty()) {
        return "NONE";
    }
    std::string out = format_rank(rows[0]);
    for (std::size_t i = 1; i < rows.size(); ++i) {
        out += "\n" + format_rank(rows[i]);
    }
    return out;
}
