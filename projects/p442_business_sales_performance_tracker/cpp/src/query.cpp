#include "app.hpp"

bool matches(const Sale &rec, const std::string &rep, int month,
             const std::string &region) {
    if (rep != "ALL" && rec.rep != rep) {
        return false;
    }
    if (month != 0 && rec.month != month) {
        return false;
    }
    if (region != "ALL" && rec.region != region) {
        return false;
    }
    return true;
}

static bool sale_less(const Sale *left, const Sale *right) {
    if (left->amount != right->amount) {
        return left->amount > right->amount;
    }
    return left->id < right->id;
}

std::vector<const Sale *> select_rows(const Ledger &ledger,
                                      const std::string &rep, int month,
                                      const std::string &region) {
    std::vector<const Sale *> rows;
    for (std::size_t i = 0; i < ledger.sales.size(); ++i) {
        const Sale &rec = ledger.sales[i];
        if (matches(rec, rep, month, region)) {
            rows.push_back(&rec);
        }
    }
    std::sort(rows.begin(), rows.end(), sale_less);
    return rows;
}

std::string format_row(const Sale &rec) {
    std::string out = "SALE " + rec.id + " " + rec.rep + " " + rec.region;
    out += " " + std::to_string(rec.amount);
    out += " " + std::to_string(rec.units);
    out += " " + std::to_string(rec.month);
    return out;
}

std::string run_query(const Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 3) {
        return "ERR SYNTAX";
    }
    std::string rep = tokens[1];
    if (rep != "ALL" && !is_ident(rep)) {
        return "ERR ARG";
    }
    int month = 0;
    std::string code = check_month(tokens[2], true, month);
    if (code != "OK") {
        return code;
    }
    std::string region = tokens[3];
    if (region != "ALL" && !is_ident(region)) {
        return "ERR ARG";
    }
    std::vector<const Sale *> rows = select_rows(ledger, rep, month, region);
    if (rows.empty()) {
        return "NONE";
    }
    std::string out = format_row(*rows[0]);
    for (std::size_t i = 1; i < rows.size(); ++i) {
        out += "\n" + format_row(*rows[i]);
    }
    return out;
}
