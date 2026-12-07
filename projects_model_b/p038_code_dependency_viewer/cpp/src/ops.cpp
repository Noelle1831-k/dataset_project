#include "common.hpp"

using namespace std;

namespace engine {
static const string REGISTER_USAGE = "REGISTER id kind complexity [deps=...]";
static const string UPDATE_USAGE = "UPDATE id [kind=...] [complexity=...] [deps=...]";
static const string REMOVE_USAGE = "REMOVE id";
static const string ROLLBACK_USAGE = "ROLLBACK n";

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::stateLine(const string &verb, const Node &node) const {
    ostringstream out;
    out << "OK " << verb << " id=" << node.ident << " kind=" << node.kind
        << " complexity=" << node.complexity << " deps=" << node.deps.size()
        << " nodes=" << registry_.count() << " edges=" << registry_.edges();
    return out.str();
}

void OperationEngine::checkDeps(const string &ident,
                                 const vector<string> &deps) const {
    for (const string &dep : deps) {
        if (!registry_.exists(dep)) {
            fail("DEP_NOT_FOUND", dep);
        }
    }
    buildNode(ident, KIND_MODULE, 0, deps);
}

vector<string> OperationEngine::registerCommand(
    const vector<string> &tokens) {
    if (tokens.size() != 3 && tokens.size() != 4) {
        fail("ARGS", REGISTER_USAGE);
    }
    string ident = parseIdent(tokens[0]);
    string kind = parseKind(tokens[1]);
    int complexity = static_cast<int>(parseUnsigned(
        tokens[2], MIN_COMPLEXITY, MAX_COMPLEXITY, "complexity"));
    vector<string> deps;
    if (tokens.size() == 4) {
        map<string, string> options =
            parseOptions({tokens[3]}, {"deps"});
        deps = parseDeps(options["deps"]);
    }
    if (registry_.exists(ident)) {
        fail("DUPLICATE", ident);
    }
    checkDeps(ident, deps);
    Node node = buildNode(ident, kind, complexity, deps);
    journal_.record(registry_);
    registry_.add(node);
    return {stateLine("REGISTER", node)};
}

vector<string> OperationEngine::updateCommand(const vector<string> &tokens) {
    if (tokens.size() < 2 || tokens.size() > 4) {
        fail("ARGS", UPDATE_USAGE);
    }
    string ident = parseIdent(tokens[0]);
    vector<string> tail(tokens.begin() + 1, tokens.end());
    map<string, string> options =
        parseOptions(tail, {"kind", "complexity", "deps"});
    if (options.empty()) {
        fail("ARGS", UPDATE_USAGE);
    }
    Node old = registry_.get(ident);
    string kind = hasOption(options, "kind") ? parseKind(options["kind"])
                                             : old.kind;
    int complexity = old.complexity;
    if (hasOption(options, "complexity")) {
        complexity = static_cast<int>(parseUnsigned(
            options["complexity"], MIN_COMPLEXITY, MAX_COMPLEXITY,
            "complexity"));
    }
    vector<string> deps = hasOption(options, "deps")
                              ? parseDeps(options["deps"]) : old.deps;
    checkDeps(ident, deps);
    Node node = buildNode(ident, kind, complexity, deps);
    journal_.record(registry_);
    registry_.replace(node);
    return {stateLine("UPDATE", node)};
}

vector<string> OperationEngine::removeCommand(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        fail("ARGS", REMOVE_USAGE);
    }
    string ident = parseIdent(tokens[0]);
    registry_.get(ident);
    vector<string> dependents = registry_.directDependents(ident);
    if (!dependents.empty()) {
        fail("IN_USE", ident + " dependents=" +
                            to_string(dependents.size()));
    }
    journal_.record(registry_);
    registry_.remove(ident);
    return {"OK REMOVE id=" + ident + " nodes=" +
            to_string(registry_.count()) + " edges=" +
            to_string(registry_.edges())};
}

vector<string> OperationEngine::rollbackCommand(
    const vector<string> &tokens) {
    if (tokens.size() != 1) {
        fail("ARGS", ROLLBACK_USAGE);
    }
    int steps = static_cast<int>(parseUnsigned(tokens[0], 1, 100, "steps"));
    size_t restored = journal_.rollback(registry_, steps);
    return {"OK ROLLBACK restored=" + to_string(restored) + " nodes=" +
            to_string(registry_.count()) + " edges=" +
            to_string(registry_.edges()) + " history=" +
            to_string(journal_.size())};
}
}  // namespace engine
