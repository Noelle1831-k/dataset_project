#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

using Handler = vector<string> (*)(OperationEngine &, const vector<string> &);

vector<string> opCategory(OperationEngine &engine, const vector<string> &args) {
    if (args.size() != 2) {
        throw LexError("SYNTAX");
    }
    string name = parseName(args[0]);
    i64 budget = parseIntToken(args[1], 0, MAX_BUDGET);
    if (engine.repo.contains(name)) {
        throw LexError("DUP");
    }
    engine.journal.record("CATEGORY", name, nullptr, engine.income, engine.incomeEntries);
    Category category;
    category.name = name;
    category.budget = budget;
    engine.repo.add(category);
    char line[160];
    snprintf(line, sizeof(line), "OK CATEGORY name=%s budget=%lld", name.c_str(),
             static_cast<long long>(budget));
    return vector<string>{line};
}

vector<string> opExpense(OperationEngine &engine, const vector<string> &args) {
    if (args.size() != 3) {
        throw LexError("SYNTAX");
    }
    string name = parseName(args[0]);
    i64 amount = parseIntToken(args[1], 1, MAX_EXPENSE);
    i64 day = parseIntToken(args[2], DAY_MIN, DAY_MAX);
    Category &category = engine.repo.require(name);
    Snapshot before = snapshotOf(category);
    engine.journal.record("EXPENSE", name, &before, engine.income, engine.incomeEntries);
    category.spent += amount;
    category.count += 1;
    char line[192];
    snprintf(line, sizeof(line),
             "OK EXPENSE name=%s amount=%lld day=%lld spent=%lld remaining=%lld status=%s",
             name.c_str(), static_cast<long long>(amount), static_cast<long long>(day),
             static_cast<long long>(category.spent),
             static_cast<long long>(category.remaining()), category.status());
    return vector<string>{line};
}

vector<string> opIncome(OperationEngine &engine, const vector<string> &args) {
    if (args.size() != 1) {
        throw LexError("SYNTAX");
    }
    i64 amount = parseIntToken(args[0], 1, MAX_INCOME);
    engine.journal.record("INCOME", "", nullptr, engine.income, engine.incomeEntries);
    engine.income += amount;
    engine.incomeEntries += 1;
    char line[128];
    snprintf(line, sizeof(line), "OK INCOME total=%lld entries=%lld",
             static_cast<long long>(engine.income),
             static_cast<long long>(engine.incomeEntries));
    return vector<string>{line};
}

vector<string> opUpdate(OperationEngine &engine, const vector<string> &args) {
    if (args.size() != 2) {
        throw LexError("SYNTAX");
    }
    string name = parseName(args[0]);
    i64 budget = parseIntToken(args[1], 0, MAX_BUDGET);
    Category &category = engine.repo.require(name);
    Snapshot before = snapshotOf(category);
    engine.journal.record("UPDATE", name, &before, engine.income, engine.incomeEntries);
    category.budget = budget;
    char line[160];
    snprintf(line, sizeof(line), "OK UPDATE name=%s budget=%lld spent=%lld status=%s",
             name.c_str(), static_cast<long long>(budget),
             static_cast<long long>(category.spent), category.status());
    return vector<string>{line};
}

vector<string> opRemove(OperationEngine &engine, const vector<string> &args) {
    if (args.size() != 1) {
        throw LexError("SYNTAX");
    }
    string name = parseName(args[0]);
    Category &category = engine.repo.require(name);
    Snapshot before = snapshotOf(category);
    engine.journal.record("REMOVE", name, &before, engine.income, engine.incomeEntries);
    engine.repo.drop(name);
    char line[128];
    snprintf(line, sizeof(line), "OK REMOVE name=%s cats=%d", name.c_str(),
             static_cast<int>(engine.repo.count()));
    return vector<string>{line};
}

vector<string> opFilter(OperationEngine &engine, const vector<string> &args) {
    return runFilter(engine.repo, args);
}

vector<string> opLeaderboard(OperationEngine &engine, const vector<string> &args) {
    return runLeaderboard(engine.repo, args);
}

vector<string> opReport(OperationEngine &engine, const vector<string> &args) {
    if (!args.empty()) {
        throw LexError("ARG");
    }
    return buildReport(engine);
}

vector<string> opRollback(OperationEngine &engine, const vector<string> &args) {
    Options opts = splitOptions(args, {"steps"});
    if (!hasKey(opts, "steps")) {
        throw LexError("ARG");
    }
    i64 steps = parseIntToken(optionValue(opts, "steps"), 1, 10000);
    if (steps > static_cast<i64>(engine.journal.size())) {
        throw LexError("RANGE");
    }
    pair<i64, i64> restored =
        engine.journal.rollback(static_cast<size_t>(steps), engine.repo);
    engine.income = restored.first;
    engine.incomeEntries = restored.second;
    char line[128];
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%lld cats=%d income=%lld",
             static_cast<long long>(steps), static_cast<int>(engine.repo.count()),
             static_cast<long long>(engine.income));
    return vector<string>{line};
}

}  // namespace

vector<string> OperationEngine::dispatch(const string &verb,
                                         const vector<string> &args) {
    static const map<string, Handler> handlers = {
        {"CATEGORY", opCategory},       {"EXPENSE", opExpense},
        {"INCOME", opIncome},           {"UPDATE", opUpdate},
        {"REMOVE", opRemove},           {"FILTER", opFilter},
        {"LEADERBOARD", opLeaderboard}, {"REPORT", opReport},
        {"ROLLBACK", opRollback},
    };
    auto found = handlers.find(verb);
    if (found == handlers.end()) {
        return vector<string>{"ERR SYNTAX"};
    }
    try {
        return found->second(*this, args);
    } catch (const LexError &error) {
        return vector<string>{"ERR " + error.code};
    } catch (...) {
        return vector<string>{"ERR SYNTAX"};
    }
}
