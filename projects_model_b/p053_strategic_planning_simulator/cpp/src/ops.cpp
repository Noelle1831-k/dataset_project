#include "common.hpp"

using namespace std;
using namespace engine;

string OperationEngine::init(const string& name, i64 budget, i64 target) {
    if (state.initialized) {
        throw Error("STATE");
    }
    state.initialized = true;
    state.name = name;
    state.budget = budget;
    state.target = target;
    state.turn = 0;
    return "INIT name=" + name + " budget=" + to_string(budget) +
           " target=" + to_string(target) + " turn=0";
}

string OperationEngine::register_plan(const string& pid, const string& sector,
                                      i64 priority, i64 cost) {
    if (!state.initialized) {
        throw Error("STATE");
    }
    if (state.registry.contains(pid)) {
        throw Error("CONFLICT");
    }
    Plan plan;
    plan.pid = pid;
    plan.sector = sector;
    plan.priority = priority;
    plan.cost = cost;
    state.registry.add(plan);
    return "REGISTERED id=" + pid + " sector=" + sector + " priority=" +
           to_string(priority) + " cost=" + to_string(cost);
}

string OperationEngine::act(const string& pid, i64 amount) {
    if (!state.initialized) {
        throw Error("STATE");
    }
    Plan* plan = state.registry.get(pid);
    if (plan == nullptr) {
        throw Error("NOT_FOUND");
    }
    if (domain::plan_status(*plan) == "complete") {
        throw Error("CONFLICT");
    }
    if (amount > state.budget) {
        throw Error("BUDGET");
    }
    i64 applied = domain::effective_gain(amount, plan->sector);
    i64 remaining = plan->cost - plan->progress;
    if (applied > remaining) {
        applied = remaining;
    }
    Transaction entry;
    entry.pid = pid;
    entry.progress_before = plan->progress;
    entry.spent_before = plan->spent;
    entry.budget_before = state.budget;
    entry.turn_before = state.turn;
    entry.amount = amount;
    state.journal.record(entry);
    plan->progress += applied;
    plan->spent += amount;
    state.budget -= amount;
    state.turn += 1;
    return "ACT id=" + pid + " turn=" + to_string(state.turn) + " progress=" +
           to_string(plan->progress) + " applied=" + to_string(applied) +
           " budget=" + to_string(state.budget) + " status=" +
           domain::plan_status(*plan);
}

string OperationEngine::undo(i64 steps) {
    if (!state.initialized) {
        throw Error("STATE");
    }
    if (steps < 1 || steps > static_cast<i64>(state.journal.depth())) {
        throw Error("UNDO");
    }
    for (i64 index = 0; index < steps; ++index) {
        Transaction entry = state.journal.pop_last();
        Plan* plan = state.registry.get(entry.pid);
        plan->progress = entry.progress_before;
        plan->spent = entry.spent_before;
        state.budget = entry.budget_before;
        state.turn = entry.turn_before;
    }
    return "UNDO steps=" + to_string(steps) + " budget=" + to_string(state.budget) +
           " turn=" + to_string(state.turn) + " remaining=" +
           to_string(state.journal.depth());
}
