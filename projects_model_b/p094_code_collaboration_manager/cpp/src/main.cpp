#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> KEYS_CREATE = {"id", "owner", "lines", "priority"};
static const vector<string> KEYS_REVIEW = {"id", "lines"};
static const vector<string> KEYS_CONFLICT = {"id", "delta"};
static const vector<string> KEYS_ONE = {"id"};
static const vector<string> KEYS_FILTER = {"min_score", "status", "top"};
static const vector<string> KEYS_ROLLBACK = {"steps"};

void requireKeys(const map<string, string>& pairs, const vector<string>& required) {
    for (const string& key : required) {
        if (pairs.find(key) == pairs.end()) {
            throw EngineError(Status::Syntax);
        }
    }
}

vector<string> handleCreate(OperationEngine& engine, const map<string, string>& pairs) {
    requireKeys(pairs, KEYS_CREATE);
    const string eid = parseIdent(pairs.at("id"));
    const string owner = parseIdent(pairs.at("owner"), 12);
    const i64 lines = parseInteger(pairs.at("lines"), MIN_LINES, MAX_LINES);
    const i64 priority = parseInteger(pairs.at("priority"), MIN_PRIORITY, MAX_PRIORITY);
    const Workspace workspace = engine.create(eid, owner, lines, priority);
    return {"OK CREATE id=" + workspace.eid + " rev=" + to_string(workspace.rev) +
            " status=" + workspace.status + " score=" + to_string(computeScore(workspace))};
}

vector<string> handleReview(OperationEngine& engine, const map<string, string>& pairs) {
    requireKeys(pairs, KEYS_REVIEW);
    const Workspace workspace = engine.review(parseIdent(pairs.at("id")),
                                              parseInteger(pairs.at("lines"), 1, MAX_LINES));
    return {"OK REVIEW id=" + workspace.eid + " reviewed=" + to_string(workspace.reviewed) +
            " coverage_bp=" + to_string(coverageBp(workspace)) +
            " score=" + to_string(computeScore(workspace))};
}

vector<string> handleConflict(OperationEngine& engine, const map<string, string>& pairs) {
    requireKeys(pairs, KEYS_CONFLICT);
    const i64 delta = parseInteger(pairs.at("delta"), -10, 10);
    if (delta == 0) {
        throw EngineError(Status::Arg);
    }
    const Workspace workspace = engine.conflict(parseIdent(pairs.at("id")), delta);
    return {"OK CONFLICT id=" + workspace.eid + " conflicts=" + to_string(workspace.conflicts) +
            " score=" + to_string(computeScore(workspace))};
}

vector<string> handleMerge(OperationEngine& engine, const map<string, string>& pairs) {
    requireKeys(pairs, KEYS_ONE);
    const Workspace workspace = engine.merge(parseIdent(pairs.at("id")));
    return {"OK MERGE id=" + workspace.eid + " rev=" + to_string(workspace.rev) +
            " status=" + workspace.status + " score=" + to_string(computeScore(workspace))};
}

vector<string> handleReport(OperationEngine& engine, const map<string, string>& pairs) {
    requireKeys(pairs, KEYS_ONE);
    return {formatDetail(engine.lookup(parseIdent(pairs.at("id"))))};
}

vector<string> handleFilter(OperationEngine& engine, const map<string, string>& pairs) {
    requireKeys(pairs, {"min_score"});
    const i64 minScore = parseInteger(pairs.at("min_score"), 0, 100);
    string statusFilter;
    if (pairs.find("status") != pairs.end()) {
        if (!resolveStatus(pairs.at("status"), statusFilter)) {
            throw EngineError(Status::Arg);
        }
    }
    const i64 limit = pairs.find("top") == pairs.end()
                          ? -1
                          : parseInteger(pairs.at("top"), 1, MAX_TOP);
    return runFilter(engine.registry, minScore, statusFilter, limit);
}

vector<string> handleRollback(OperationEngine& engine, const map<string, string>& pairs) {
    requireKeys(pairs, KEYS_ROLLBACK);
    const i64 restored = engine.rollback(parseInteger(pairs.at("steps"), 1, MAX_STEPS));
    return {"OK ROLLBACK steps=" + to_string(restored) +
            " remaining=" + to_string(engine.journal.size())};
}

vector<string> dispatch(OperationEngine& engine, const string& command,
                        const vector<string>& tokens) {
    if (command == "CREATE") {
        return handleCreate(engine, parsePairs(tokens, KEYS_CREATE));
    }
    if (command == "REVIEW") {
        return handleReview(engine, parsePairs(tokens, KEYS_REVIEW));
    }
    if (command == "CONFLICT") {
        return handleConflict(engine, parsePairs(tokens, KEYS_CONFLICT));
    }
    if (command == "MERGE") {
        return handleMerge(engine, parsePairs(tokens, KEYS_ONE));
    }
    if (command == "REPORT") {
        return handleReport(engine, parsePairs(tokens, KEYS_ONE));
    }
    if (command == "FILTER") {
        return handleFilter(engine, parsePairs(tokens, KEYS_FILTER));
    }
    if (command == "ROLLBACK") {
        return handleRollback(engine, parsePairs(tokens, KEYS_ROLLBACK));
    }
    throw EngineError(Status::Unknown);
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            const string command = commandOf(tokens);
            if (command == "EXIT" || command == "QUIT") {
                cout << "BYE\n";
                return 0;
            }
            for (const string& output : dispatch(engine, command, tokens)) {
                cout << output << "\n";
            }
        } catch (const EngineError& error) {
            cout << "ERR " << statusName(error.code) << "\n";
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
