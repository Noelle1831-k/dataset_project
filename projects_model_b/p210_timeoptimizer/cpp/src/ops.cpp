#include "common.hpp"

namespace engine {

using namespace std;

Engine::Engine(Registry &registry) : registry_(registry) {}

void Engine::check_refs(const vector<string> &deps) const {
    if (!registry_.missing_deps(deps).empty()) throw DomainException{"NOT_FOUND"};
}

Task Engine::add(const map<string, string> &values) {
    Task task = dom_build_task(values);
    check_refs(task.deps);
    if (reg_creates_cycle(registry_.all_tasks(), task.ident, task.deps)) {
        throw DomainException{"CYCLE"};
    }
    registry_.insert(task);
    return task;
}

Task Engine::update(const map<string, string> &values) {
    auto id_it = values.find("id");
    if (id_it == values.end()) throw DomainException{"ARG"};
    string ident;
    if (!lex_decode_id(id_it->second, ident)) throw DomainException{"ARG"};
    Task current = dom_clone(registry_.require(ident));
    Task candidate = dom_apply_update(current, values);
    check_refs(candidate.deps);
    if (reg_creates_cycle(registry_.all_tasks(), ident, candidate.deps)) {
        throw DomainException{"CYCLE"};
    }
    registry_.replace(candidate);
    return candidate;
}

pair<Task, int> Engine::remove(const map<string, string> &values) {
    auto id_it = values.find("id");
    if (values.size() != 1 || id_it == values.end()) throw DomainException{"ARG"};
    string ident;
    if (!lex_decode_id(id_it->second, ident)) throw DomainException{"ARG"};
    return registry_.remove(ident);
}

Plan Engine::schedule() const {
    return srch_plan_pending(registry_.all_tasks());
}

vector<string> Engine::filter(const map<string, string> &values) const {
    return srch_filter(registry_.all_tasks(), values);
}

string Engine::report(int version) const {
    return met_report(registry_.all_tasks(), schedule(), version);
}

int Engine::rollback(int target, Journal &journal) {
    vector<Task> tasks = journal.restore(target);
    registry_.clear();
    for (const Task &task : tasks) registry_.insert(task);
    return journal.record(registry_.all_tasks());
}

Registry &Engine::registry() {
    return registry_;
}

}  // namespace engine
