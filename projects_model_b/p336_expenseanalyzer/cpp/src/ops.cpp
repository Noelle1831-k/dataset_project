#include "common.hpp"

using namespace std;
using namespace engine;

void OperationEngine::remember() {
    journal.remember(registry.snapshot(), budget);
}

vector<string> OperationEngine::execute(const string &command,
                                        const vector<string> &args) {
    try {
        if (command == "REGISTER") {
            return applyRegister(args);
        } else if (command == "UPDATE") {
            return applyUpdate(args);
        } else if (command == "REMOVE") {
            return applyRemove(args);
        } else if (command == "INSPECT") {
            return applyInspect(args);
        } else if (command == "FILTER") {
            return applyFilter(args);
        } else if (command == "LEADERBOARD") {
            return applyLeaderboard(args);
        } else if (command == "REPORT") {
            return applyReport(args);
        } else if (command == "BUDGET") {
            return applyBudget(args);
        } else if (command == "ROLLBACK") {
            return applyRollback(args);
        }
        throw ProtocolError("SYNTAX");
    } catch (const ProtocolError &error) {
        return {"ERR " + error.code};
    } catch (...) {
        return {"ERR DOMAIN"};
    }
}

vector<string> OperationEngine::applyRegister(const vector<string> &args) {
    requireArity(args, 4);
    string recordId = parseName(args[0], ID_MAX, "id");
    string category = parseName(args[1], CATEGORY_MAX, "category");
    i64 amount = parseInteger(args[2], 1, AMOUNT_MAX, "amount");
    i64 flagValue = parseInteger(args[3], 0, 1, "essential");
    if (registry.contains(recordId)) {
        throw ProtocolError("CONFLICT");
    }
    if (registry.size() >= 2000) {
        throw ProtocolError("LIMIT");
    }
    remember();
    registry.insert(makeExpense(recordId, category, amount, static_cast<int>(flagValue)));
    return {"OK REGISTERED " + recordId};
}

vector<string> OperationEngine::applyUpdate(const vector<string> &args) {
    requireArity(args, 2);
    string recordId = parseName(args[0], ID_MAX, "id");
    i64 amount = parseInteger(args[1], 1, AMOUNT_MAX, "amount");
    const Expense *old = registry.get(recordId);
    if (old == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    string category = old->category;
    int essential = old->essential;
    remember();
    registry.put(makeExpense(recordId, category, amount, essential));
    return {"OK UPDATED " + recordId};
}

vector<string> OperationEngine::applyRemove(const vector<string> &args) {
    requireArity(args, 1);
    string recordId = parseName(args[0], ID_MAX, "id");
    if (!registry.contains(recordId)) {
        throw ProtocolError("NOT_FOUND");
    }
    remember();
    registry.remove(recordId);
    return {"OK REMOVED " + recordId};
}

vector<string> OperationEngine::applyInspect(const vector<string> &args) {
    requireArity(args, 1);
    string recordId = parseName(args[0], ID_MAX, "id");
    const Expense *item = registry.get(recordId);
    if (item == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    return renderRecord(*item);
}

vector<string> OperationEngine::applyFilter(const vector<string> &args) {
    requireArity(args, 3);
    string category = args[0];
    if (category != "*") {
        category = parseName(category, CATEGORY_MAX, "category");
    }
    i64 low = parseInteger(args[1], 0, BUDGET_MAX, "min");
    i64 high = parseInteger(args[2], 0, BUDGET_MAX, "max");
    if (low > high) {
        throw ProtocolError("DOMAIN");
    }
    return renderFilter(filterRecords(registry.records(), category, low, high));
}

vector<string> OperationEngine::applyLeaderboard(const vector<string> &args) {
    requireArity(args, 1);
    i64 limitValue = parseInteger(args[0], 1, 100, "k");
    return renderLeaderboard(
        rankCategories(registry.categoryTotals(), static_cast<int>(limitValue)));
}

vector<string> OperationEngine::applyReport(const vector<string> &args) {
    requireArity(args, 0);
    return renderReport(calculate(registry.records(), budget));
}

vector<string> OperationEngine::applyBudget(const vector<string> &args) {
    requireArity(args, 1);
    i64 amount = parseInteger(args[0], 0, BUDGET_MAX, "budget");
    remember();
    budget = amount;
    return {"OK BUDGET " + to_string(amount)};
}

vector<string> OperationEngine::applyRollback(const vector<string> &args) {
    requireArity(args, 1);
    i64 stepsValue = parseInteger(args[0], 1, 100000, "steps");
    if (journal.depth() == 0) {
        throw ProtocolError("EMPTY");
    }
    Snapshot saved;
    if (!journal.rollback(static_cast<int>(stepsValue), saved)) {
        throw ProtocolError("ROLLBACK");
    }
    registry.restore(saved.entries);
    budget = saved.budget;
    return {"OK ROLLBACK " + to_string(stepsValue)};
}
