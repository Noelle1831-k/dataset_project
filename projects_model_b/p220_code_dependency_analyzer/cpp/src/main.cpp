#include "common.hpp"

using namespace std;

namespace engine {

class App {
public:
    Registry reg;
    OperationEngine engine;
    JournalLog journal;

    App() : engine(reg) {}

    Result mutate(const string& label, const function<Result()>& call) {
        Snapshot snap = journal.capture(reg, label);
        Result result = call();
        if (result.ok) journal.push(snap);
        return result;
    }

    Result cmdRegister(const vector<string>& tokens) {
        expectArity(tokens, 3);
        string name = decodeModule(tokens, 1);
        i64 loc = decodeCount(tokens, 2, 0, MAX_LOC);
        return mutate("REGISTER", [this, name, loc]() {
            return engine.registerNode(name, loc);
        });
    }

    Result cmdDepend(const vector<string>& tokens) {
        expectArity(tokens, 3);
        string src = decodeModule(tokens, 1);
        string dst = decodeModule(tokens, 2);
        return mutate("DEPEND", [this, src, dst]() { return engine.depend(src, dst); });
    }

    Result cmdUndepend(const vector<string>& tokens) {
        expectArity(tokens, 3);
        string src = decodeModule(tokens, 1);
        string dst = decodeModule(tokens, 2);
        return mutate("UNDEPEND", [this, src, dst]() { return engine.undepend(src, dst); });
    }

    Result cmdRemove(const vector<string>& tokens) {
        expectArity(tokens, 2);
        string name = decodeModule(tokens, 1);
        return mutate("REMOVE", [this, name]() { return engine.removeNode(name); });
    }

    Result cmdAnalyze(const vector<string>& tokens) {
        expectArity(tokens, 1);
        return engine.analyze();
    }

    Result cmdImpact(const vector<string>& tokens) {
        expectArity(tokens, 2);
        return impactLines(reg, decodeModule(tokens, 1));
    }

    Result cmdInspect(const vector<string>& tokens) {
        expectArity(tokens, 2);
        string name = decodeModule(tokens, 1);
        const Node* node = reg.get(name);
        if (node == nullptr) {
            return Result{false, {renderErr({"NOENT", "INSPECT", name})}};
        }
        string deps;
        for (const string& dep : node->out) {
            if (!deps.empty()) deps += ",";
            deps += dep;
        }
        if (deps.empty()) deps = "-";
        string head = "INSPECT " + name + " loc=" + to_string(node->loc) +
                      " out=" + to_string(node->out.size()) +
                      " in=" + to_string(node->in.size()) + " deps=" + deps;
        return Result{true, {renderHead(head)}};
    }

    Result cmdLeaderboard(const vector<string>& tokens) {
        expectRangeArity(tokens, 1, 2);
        i64 k = decodeOptionalCount(tokens, 1, 5, 1, MAX_K);
        return leaderboardLines(reg, k);
    }

    Result cmdMetrics(const vector<string>& tokens) {
        expectArity(tokens, 1);
        return metricsLines(reg);
    }

    Result cmdRollback(const vector<string>& tokens) {
        expectRangeArity(tokens, 1, 2);
        i64 steps = decodeOptionalCount(tokens, 1, 1, 1, MAX_STEPS);
        if (journal.depth() == 0) {
            return Result{false, {renderErr({"EMPTY", "ROLLBACK"})}};
        }
        i64 done = journal.rollback(reg, steps);
        string head = "ROLLBACK " + to_string(done) + " " + to_string(reg.nodeCount()) +
                      " " + to_string(reg.edgeCount());
        return Result{true, {renderHead(head)}};
    }

    vector<string> dispatch(const vector<string>& tokens) {
        if (tokens.empty()) return {};
        string cmd;
        try {
            cmd = canonicalCommand(tokens[0]);
        } catch (const TokenError&) {
            return {renderErr({"UNKNOWN", "-"})};
        }
        try {
            if (cmd == "REGISTER") return cmdRegister(tokens).lines;
            if (cmd == "DEPEND") return cmdDepend(tokens).lines;
            if (cmd == "UNDEPEND") return cmdUndepend(tokens).lines;
            if (cmd == "REMOVE") return cmdRemove(tokens).lines;
            if (cmd == "ANALYZE") return cmdAnalyze(tokens).lines;
            if (cmd == "IMPACT") return cmdImpact(tokens).lines;
            if (cmd == "INSPECT") return cmdInspect(tokens).lines;
            if (cmd == "LEADERBOARD") return cmdLeaderboard(tokens).lines;
            if (cmd == "METRICS") return cmdMetrics(tokens).lines;
            if (cmd == "ROLLBACK") return cmdRollback(tokens).lines;
        } catch (const TokenError&) {
            return {renderErr({"ARGS", cmd})};
        }
        return {renderErr({"UNKNOWN", cmd})};
    }
};

static string upperOf(const string& token) {
    string upper = token;
    for (size_t i = 0; i < upper.size(); i += 1) {
        upper[i] = static_cast<char>(toupper(static_cast<unsigned char>(upper[i])));
    }
    return upper;
}

int runCli() {
    App app;
    string line;
    vector<string> out;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) continue;
        string verb = upperOf(tokens[0]);
        if (verb == "EXIT" || verb == "QUIT") break;
        vector<string> produced = app.dispatch(tokens);
        for (const string& row : produced) out.push_back(row);
    }
    for (const string& row : out) cout << row << "\n";
    return 0;
}

}  // namespace engine

int main() {
    using namespace engine;
    return runCli();
}
