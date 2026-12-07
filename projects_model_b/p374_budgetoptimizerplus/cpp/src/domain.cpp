#include "common.hpp"

using namespace std;
using namespace engine;

const i64 MAX_MONEY = 1000000000LL;
const i64 MAX_FILTER = 1000000000000LL;
const char* const STATUS_ACTIVE = "ACTIVE";

string engine::category(const string& raw) {
    return word(upperAscii(raw), 1, 12);
}

User engine::buildUser(const map<string, string>& pairs) {
    checkKeys(pairs, {"id", "name", "income", "savings"}, {});
    User user;
    user.id = word(pairs.at("id"), 1, 12);
    user.name = word(pairs.at("name"), 1, 24);
    user.income = parseIntStrict(pairs.at("income"), 1, MAX_MONEY);
    user.savings = parseIntStrict(pairs.at("savings"), 0, 10000);
    user.status = STATUS_ACTIVE;
    return user;
}

BudgetArgs engine::validateBudget(const map<string, string>& pairs) {
    checkKeys(pairs, {"id", "category", "limit"}, {});
    BudgetArgs args;
    args.uid = word(pairs.at("id"), 1, 12);
    args.category = category(pairs.at("category"));
    args.limit = parseIntStrict(pairs.at("limit"), 0, MAX_MONEY);
    return args;
}

SpendArgs engine::validateSpend(const map<string, string>& pairs) {
    checkKeys(pairs, {"id", "category", "amount"}, {});
    SpendArgs args;
    args.uid = word(pairs.at("id"), 1, 12);
    args.category = category(pairs.at("category"));
    args.amount = parseIntStrict(pairs.at("amount"), 1, MAX_MONEY);
    return args;
}

RollbackArgs engine::validateRollback(const map<string, string>& pairs) {
    checkKeys(pairs, {"id", "steps"}, {});
    RollbackArgs args;
    args.uid = word(pairs.at("id"), 1, 12);
    args.steps = static_cast<int>(parseIntStrict(pairs.at("steps"), 1, 1000));
    return args;
}

FilterQuery engine::validateFilter(const map<string, string>& pairs) {
    checkKeys(pairs, {"category"}, {"min", "max", "sort", "order"});
    FilterQuery query;
    query.category = category(pairs.at("category"));
    query.minimum = parseIntStrict(pairs.count("min") != 0 ? pairs.at("min") : "0",
                                   0, MAX_FILTER);
    query.maximum = parseIntStrict(pairs.count("max") != 0 ? pairs.at("max") : "1000000000000",
                                   0, MAX_FILTER);
    query.sort = pairs.count("sort") != 0 ? pairs.at("sort") : "spent";
    query.order = pairs.count("order") != 0 ? pairs.at("order") : "asc";
    if (query.sort != "spent" && query.sort != "budget" && query.sort != "id" &&
        query.sort != "name") {
        fail(Status::BadArg, "ARG");
    }
    if (query.order != "asc" && query.order != "desc") fail(Status::BadArg, "ARG");
    if (query.minimum > query.maximum) fail(Status::BadArg, "RANGE");
    return query;
}

TopQuery engine::validateTop(const map<string, string>& pairs) {
    checkKeys(pairs, {"n"}, {"category"});
    TopQuery query;
    query.count = static_cast<int>(parseIntStrict(pairs.at("n"), 1, 50));
    if (pairs.count("category") != 0) {
        query.hasCategory = true;
        query.category = category(pairs.at("category"));
    }
    return query;
}
