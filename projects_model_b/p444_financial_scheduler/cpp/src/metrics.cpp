#include "common.hpp"

using namespace std;

namespace engine {

Status parseReport(const Pairs &pairs, ReportArgs &args) {
    const vector<string> allowedKeys = {"month", "horizon", "budget"};
    for (const auto &pair : pairs.values) {
        if (!contains(allowedKeys, pair.first)) return Status::Syntax;
    }
    if (missingKeys(pairs, allowedKeys)) return Status::BadArg;
    Status code = decodeInt(pairs.at("month"), args.month);
    if (code != Status::Ok) return code;
    code = decodeInt(pairs.at("horizon"), args.horizon);
    if (code != Status::Ok) return code;
    code = decodeInt(pairs.at("budget"), args.budget);
    if (code != Status::Ok) return code;
    if (args.month < 1 || args.month > 12) return Status::Range;
    if (args.horizon < 1 || args.horizon > 31) return Status::Range;
    if (args.budget < 0 || args.budget > BUDGET_MAX) return Status::Range;
    return Status::Ok;
}

static i64 totalOf(const vector<Entry> &entries, const string &kind) {
    i64 total = 0;
    for (const Entry &entry : entries) {
        if (entry.kind == kind) total += entry.amount;
    }
    return total;
}

static i64 findShortfall(const vector<Entry> &due, i64 horizon, i64 budget) {
    i64 balance = budget;
    for (i64 day = 1; day <= horizon; day += 1) {
        for (const Entry &entry : due) {
            if (entry.day == day && entry.kind == KIND_INCOME) balance += entry.amount;
        }
        for (const Entry &entry : due) {
            if (entry.day == day && entry.kind == KIND_EXPENSE) {
                balance -= entry.amount;
                if (balance < 0) return day;
            }
        }
    }
    return 0;
}

ReportResult project(const Registry &registry, const ReportArgs &args) {
    vector<Entry> due;
    for (const Entry &entry : registry.entries()) {
        if (entry.status != STATUS_ACTIVE) continue;
        if (!inMonthScope(entry, static_cast<int>(args.month))) continue;
        if (entry.day <= args.horizon) due.push_back(entry);
    }
    ReportResult result;
    result.income = totalOf(due, KIND_INCOME);
    result.expense = totalOf(due, KIND_EXPENSE);
    result.net = result.income - result.expense;
    if (result.income > 0) result.ratio = result.expense * 10000 / result.income;
    else result.ratio = result.expense > 0 ? 10000 : 0;
    result.count = static_cast<i64>(due.size());
    result.shortfall = findShortfall(due, args.horizon, args.budget);
    if (result.shortfall > 0) result.alert = "CRITICAL";
    else if (result.ratio >= RATIO_TIGHT) result.alert = "TIGHT";
    else result.alert = "SAFE";
    return result;
}

vector<string> renderReport(const ReportResult &result) {
    return {
        "INCOME " + to_string(result.income),
        "EXPENSE " + to_string(result.expense),
        "NET " + to_string(result.net),
        "RATIO " + to_string(result.ratio),
        "COUNT " + to_string(result.count),
        "SHORTFALL " + to_string(result.shortfall),
        "ALERT " + result.alert,
    };
}

} // namespace engine
