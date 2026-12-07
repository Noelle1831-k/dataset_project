#include "common.hpp"
using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::registerProject(const vector<string> &tokens) {
    if (tokens.size() != 3) {
        fail("SYNTAX");
    }
    string ident = decodeId(tokens[0]);
    i64 budget = decodeInt(tokens[1], 1, BUDGET_MAX);
    i64 deadline = decodeInt(tokens[2], 0, DEADLINE_MAX);
    if (registry_.contains(ident)) {
        fail("EXISTS");
    }
    Project project = buildProject(ident, budget, deadline);
    registry_.add(project);
    journal_.recordRegister(ident);
    return {"OK REGISTER id=" + ident + " status=" + deriveStatus(project)};
}

vector<string> OperationEngine::updateProject(const vector<string> &tokens) {
    if (tokens.size() != 3) {
        fail("SYNTAX");
    }
    string ident = decodeId(tokens[0]);
    i64 progressDelta = decodeInt(tokens[1], -10000, 10000);
    i64 spendDelta = decodeInt(tokens[2], -BUDGET_MAX, BUDGET_MAX);
    Project project = registry_.get(ident);
    journal_.recordSnapshot("update", project);
    Project updated = applyUpdate(project, progressDelta, spendDelta);
    registry_.replace(updated);
    return {"OK UPDATE id=" + ident + " progress=" + to_string(updated.progress) +
            " spent=" + to_string(updated.spent) + " status=" + deriveStatus(updated) +
            " risk=" + to_string(riskScore(updated))};
}

vector<string> OperationEngine::removeProject(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        fail("SYNTAX");
    }
    string ident = decodeId(tokens[0]);
    Project project = registry_.get(ident);
    journal_.recordSnapshot("remove", project);
    registry_.remove(ident);
    return {"OK REMOVE id=" + ident};
}

vector<string> OperationEngine::rollback(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        fail("SYNTAX");
    }
    i64 steps = decodeInt(tokens[0], 1, 100000);
    if (static_cast<size_t>(steps) > journal_.remaining()) {
        fail("HISTORY");
    }
    for (i64 index = 0; index < steps; index += 1) {
        Journal::Entry entry = journal_.pop();
        if (entry.kind == "register") {
            if (registry_.contains(entry.ident)) {
                registry_.remove(entry.ident);
            }
        } else {
            registry_.restore(entry.project);
        }
    }
    return {"OK ROLLBACK steps=" + to_string(steps) + " journal=" +
            to_string(journal_.remaining()) + " count=" + to_string(registry_.count())};
}

}  // namespace engine
