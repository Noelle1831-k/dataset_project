#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &repositoryRef, JournalLog &journalRef)
    : repository(repositoryRef), journal(journalRef) {}

Plan &OperationEngine::lookup(const string &id) {
    Plan *plan = repository.get(id);
    if (plan == nullptr) throw EngineError(Status::NotFound, "plan");
    return *plan;
}

vector<string> OperationEngine::registerPlan(const Fields &fields) {
    requireFields(fields, {"id", "income", "goal"});
    string id = decodeId(fields);
    i64 income = decodeInt(fields, "income", 0, MAX_MONEY);
    i64 goal = decodeInt(fields, "goal", 0, MAX_MONEY);
    if (repository.get(id) != nullptr) throw EngineError(Status::Dup, "plan");
    journal.capture(repository.snapshot(), "REGISTER");
    repository.add(createPlan(id, income, goal));
    return {"OK REGISTER id=" + id + " income=" + to_string(income) +
            " goal=" + to_string(goal)};
}

vector<string> OperationEngine::recordEntry(const Fields &fields) {
    requireFields(fields, {"id", "kind", "category", "amount"});
    string id = decodeId(fields);
    string kind = decodeEnum(fields, "kind", {"expense", "income"});
    string category = decodeCategory(fields);
    i64 amount = decodeInt(fields, "amount", 1, MAX_MONEY);
    Plan &plan = lookup(id);
    journal.capture(repository.snapshot(), "RECORD");
    plan.records.push_back(createTransaction(kind, category, amount));
    i64 seq = repository.takeSequence();
    return {"OK RECORD id=" + id + " seq=" + to_string(seq) + " kind=" + kind +
            " category=" + category + " amount=" + to_string(amount)};
}

vector<string> OperationEngine::updatePlan(const Fields &fields) {
    requireFields(fields, {"id"}, {"income", "goal"});
    if (fields.find("income") == fields.end() && fields.find("goal") == fields.end()) {
        throw EngineError(Status::BadArg, "update field");
    }
    string id = decodeId(fields);
    Plan &plan = lookup(id);
    i64 income = decodeIntDefault(fields, "income", 0, MAX_MONEY, plan.income);
    i64 goal = decodeIntDefault(fields, "goal", 0, MAX_MONEY, plan.goal);
    journal.capture(repository.snapshot(), "UPDATE");
    plan.income = income;
    plan.goal = goal;
    return {"OK UPDATE id=" + id + " income=" + to_string(income) +
            " goal=" + to_string(goal)};
}

vector<string> OperationEngine::removePlan(const Fields &fields) {
    requireFields(fields, {"id"});
    string id = decodeId(fields);
    lookup(id);
    journal.capture(repository.snapshot(), "REMOVE");
    repository.remove(id);
    return {"OK REMOVE id=" + id};
}

vector<string> OperationEngine::reportPlan(const Fields &fields) {
    requireFields(fields, {"id"});
    string id = decodeId(fields);
    return reportLines(lookup(id));
}

vector<string> OperationEngine::rankPlans(const Fields &fields) {
    return rankLines(repository, fields);
}

vector<string> OperationEngine::rollbackState(const Fields &fields) {
    requireFields(fields, {}, {"steps"});
    i64 steps = decodeIntDefault(fields, "steps", 1, 20, 1);
    RollbackOutcome outcome = journal.rollback(repository, static_cast<int>(steps));
    return {"OK ROLLBACK requested=" + to_string(steps) +
            " restored=" + to_string(outcome.restored) +
            " revision=" + to_string(outcome.revision)};
}
