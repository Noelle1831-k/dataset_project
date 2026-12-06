#include "app.hpp"

#include <iostream>

namespace pm {

namespace {

const int BUDGET_MAX = 1000000000;
const int COST_MAX = 1000000;
const int COST_MIN = 1;
const int DEADLINE_MAX = 100000;
const int PRIORITY_MAX = 5;
const int UNITS_MAX = 100;
const int TICK_MAX = 10000;
const int RANK_MAX = 1000;

void emit(const std::string &text) {
    std::cout << text << '\n';
}

bool fail(const std::string &code) {
    emit(code);
    return false;
}

std::string upperWord(const std::string &word) {
    std::string result = word;
    for (size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'a' && ch <= 'z') {
            result[index] = static_cast<char>(ch - 32);
        }
    }
    return result;
}

bool cmdInit(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        return fail("ERR ARG");
    }
    int budget = 0;
    if (!parseRange(tokens[1], 0, BUDGET_MAX, budget)) {
        return fail("ERR ARG");
    }
    state.reset(budget);
    emit("OK INIT budget=" + std::to_string(budget) + " tick=0");
    return false;
}

bool cmdAdd(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 5)) {
        return fail("ERR ARG");
    }
    if (!validId(tokens[1])) {
        return fail("ERR ID");
    }
    int cost = 0;
    int deadline = 0;
    int priority = 0;
    bool okCost = parseRange(tokens[2], COST_MIN, COST_MAX, cost);
    bool okDeadline = parseRange(tokens[3], 1, DEADLINE_MAX, deadline);
    bool okPriority = parseRange(tokens[4], 1, PRIORITY_MAX, priority);
    if (!okCost || !okDeadline || !okPriority) {
        return fail("ERR ARG");
    }
    const char *error = addProject(state, tokens[1], cost, deadline, priority);
    if (error != NULL) {
        return fail(error);
    }
    emit("OK ADD " + tokens[1] + " cost=" + std::to_string(cost) +
         " deadline=" + std::to_string(deadline) + " priority=" + std::to_string(priority));
    return false;
}

bool cmdAlloc(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 3)) {
        return fail("ERR ARG");
    }
    if (!validId(tokens[1])) {
        return fail("ERR ID");
    }
    int units = 0;
    if (!parseRange(tokens[2], 0, UNITS_MAX, units)) {
        return fail("ERR ARG");
    }
    const char *error = allocProject(state, tokens[1], units);
    if (error != NULL) {
        return fail(error);
    }
    emit("OK ALLOC " + tokens[1] + " units=" + std::to_string(units));
    return false;
}

bool cmdTick(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        return fail("ERR ARG");
    }
    int steps = 0;
    if (!parseRange(tokens[1], 1, TICK_MAX, steps)) {
        return fail("ERR ARG");
    }
    if (!state.initialized) {
        return fail("ERR STATE");
    }
    advanceTicks(state, steps);
    emit("OK TICK tick=" + std::to_string(state.tick));
    return false;
}

bool cmdDrop(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        return fail("ERR ARG");
    }
    if (!validId(tokens[1])) {
        return fail("ERR ID");
    }
    Project *project = state.find(tokens[1]);
    if (project == NULL) {
        return fail("ERR NOENT");
    }
    int refund = project->cost;
    const char *error = dropProject(state, tokens[1]);
    if (error != NULL) {
        return fail(error);
    }
    emit("OK DROP " + tokens[1] + " refund=" + std::to_string(refund));
    return false;
}

bool cmdUndo(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 1)) {
        return fail("ERR ARG");
    }
    if (!undoLast(state)) {
        return fail("ERR EMPTY");
    }
    emit("OK UNDO tick=" + std::to_string(state.tick) +
         " projects=" + std::to_string(state.liveCount()));
    return false;
}

bool cmdRank(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        return fail("ERR ARG");
    }
    int limit = 0;
    if (!parseRange(tokens[1], 0, RANK_MAX, limit)) {
        return fail("ERR ARG");
    }
    std::vector<Project *> rows = topK(state, limit);
    emit("RANK " + std::to_string(limit) + " count=" + std::to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); index += 1) {
        Project *project = rows[index];
        emit(std::to_string(index + 1) + " " + project->id +
             " score=" + std::to_string(scoreOf(*project)) +
             " progress=" + std::to_string(project->progress) +
             " status=" + std::string(statusName(project->status)));
    }
    return false;
}

bool cmdStats(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 1)) {
        return fail("ERR ARG");
    }
    emit(statsLine(state));
    return false;
}

bool cmdState(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        return fail("ERR ARG");
    }
    if (!validId(tokens[1])) {
        return fail("ERR ID");
    }
    Project *project = state.find(tokens[1]);
    if (project == NULL) {
        return fail("ERR NOENT");
    }
    emit("STATE " + project->id + " cost=" + std::to_string(project->cost) +
         " deadline=" + std::to_string(project->deadline) +
         " priority=" + std::to_string(project->priority) +
         " units=" + std::to_string(project->units) +
         " progress=" + std::to_string(project->progress) +
         " spent=" + std::to_string(project->spent) +
         " status=" + std::string(statusName(project->status)));
    return false;
}

}

bool dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string word = upperWord(tokens[0]);
    if (word == "QUIT" || word == "EOF") {
        return true;
    }
    if (word == "INIT") {
        return cmdInit(state, tokens);
    }
    if (word == "ADD") {
        return cmdAdd(state, tokens);
    }
    if (word == "ALLOC") {
        return cmdAlloc(state, tokens);
    }
    if (word == "TICK") {
        return cmdTick(state, tokens);
    }
    if (word == "DROP") {
        return cmdDrop(state, tokens);
    }
    if (word == "UNDO") {
        return cmdUndo(state, tokens);
    }
    if (word == "RANK") {
        return cmdRank(state, tokens);
    }
    if (word == "STATS") {
        return cmdStats(state, tokens);
    }
    if (word == "STATE") {
        return cmdState(state, tokens);
    }
    return fail("ERR CMD");
}

}

int main() {
    pm::State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = pm::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (pm::dispatch(state, tokens)) {
            break;
        }
    }
    return 0;
}
