#include "common.hpp"
using namespace std;
using namespace engine;

Engine::Engine() {
    jrn_append(journal, registry, "init");
}

string Engine::register_task(const Args &args) {
    lex_ensure(args, {"id", "pri", "start", "dur", "done"}, {"id", "pri", "start", "dur"});
    Task task = dom_build(args, nullptr);
    if (reg_conflict(registry, task) != nullptr) throw CliError("OVERLAP");
    reg_store(registry, task);
    jrn_append(journal, registry, "register");
    return "OK REGISTER id=" + task.id + " score=" + to_string(dom_score(task));
}

string Engine::update_task(const Args &args) {
    lex_ensure(args, {"id", "pri", "start", "dur", "done"}, {"id"});
    bool mutable_key = args.count("pri") || args.count("start") || args.count("dur") || args.count("done");
    if (!mutable_key) throw CliError("SYNTAX");
    string id = lex_id(args.at("id"));
    Task &current = reg_lookup(registry, id);
    Args patch = args;
    patch.erase("id");
    Task candidate = dom_build(patch, &current);
    if (reg_conflict(registry, candidate, id) != nullptr) throw CliError("OVERLAP");
    registry.tasks[id] = candidate;
    jrn_append(journal, registry, "update");
    return "OK UPDATE id=" + id + " score=" + to_string(dom_score(candidate));
}

string Engine::remove_task(const Args &args) {
    lex_ensure(args, {"id"}, {"id"});
    Task task = reg_erase(registry, lex_id(args.at("id")));
    jrn_append(journal, registry, "remove");
    return "OK REMOVE id=" + task.id;
}

string Engine::rollback(int steps) {
    registry = jrn_revert(journal, steps);
    Counts values = reg_counts(registry);
    return "OK ROLLBACK steps=" + to_string(steps) + " count=" + to_string(values.total);
}
