#include "common.hpp"

using namespace std;
using namespace engine;

string engine::envelopeState(i64 spent, i64 limit) {
    if (spent > limit) return "OVER";
    if (limit > 0 && spent * 10000 >= limit * 9000) return "WARN";
    return "OK";
}

string Engine::registerUser(const map<string, string>& pairs) {
    User user = buildUser(pairs);
    registry.add(user);
    return "OK REGISTER id=" + user.id + " name=" + user.name;
}

string Engine::budget(const map<string, string>& pairs) {
    BudgetArgs args = validateBudget(pairs);
    User& user = registry.get(args.uid);
    journal.push(args.uid, registry.snapshot(args.uid));
    user.budgets[args.category] = args.limit;
    return "OK BUDGET id=" + args.uid + " category=" + args.category +
           " limit=" + to_string(args.limit);
}

string Engine::spend(const map<string, string>& pairs) {
    SpendArgs args = validateSpend(pairs);
    User& user = registry.get(args.uid);
    if (user.budgets.count(args.category) == 0) fail(Status::NotFound, "NO_BUDGET");
    journal.push(args.uid, registry.snapshot(args.uid));
    i64 spent = user.spends[args.category] + args.amount;
    user.spends[args.category] = spent;
    i64 limit = user.budgets.at(args.category);
    return "OK SPEND id=" + args.uid + " category=" + args.category +
           " spent=" + to_string(spent) + " limit=" + to_string(limit) +
           " state=" + envelopeState(spent, limit);
}

string Engine::rollback(const map<string, string>& pairs) {
    RollbackArgs args = validateRollback(pairs);
    registry.get(args.uid);
    if (journal.depth(args.uid) == 0) fail(Status::Empty, "EMPTY");
    RollbackResult result = journal.rollback(args.uid, args.steps);
    registry.restore(args.uid, result.snapshot);
    i64 total = registry.totalSpent(result.snapshot);
    return "OK ROLLBACK id=" + args.uid + " steps=" + to_string(args.steps) +
           " spent=" + to_string(total) + " remaining=" +
           to_string(result.remaining);
}
