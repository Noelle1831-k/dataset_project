#include "common.hpp"
using namespace std;
using namespace engine;

string OperationEngine::add(const Fields &fields) {
    require_fields(fields, {"id", "kind", "x", "y", "w", "h", "layer", "style", "label"},
                   {"id", "kind", "x", "y", "w", "h", "layer", "style"});
    Element entry = build_element(fields);
    if (registry.has(entry.id)) throw EngineError{Status::Dup};
    journal.record(registry);
    registry.add(entry);
    return entry.id;
}

string OperationEngine::update(const Fields &fields) {
    require_fields(fields, {"id", "kind", "x", "y", "w", "h", "layer", "style", "label"},
                   {"id"});
    string id = decode_word(fields.at("id"), "id");
    Element candidate = update_element(registry.get(id), fields);
    journal.record(registry);
    registry.replace(candidate);
    return id;
}

string OperationEngine::remove(const Fields &fields) {
    require_fields(fields, {"id"}, {"id"});
    string id = decode_word(fields.at("id"), "id");
    registry.get(id);
    journal.record(registry);
    registry.remove(id);
    return id;
}

pair<i64, i64> OperationEngine::rollback(const Fields &fields) {
    i64 steps = parse_rollback(fields);
    return journal.rollback(registry, steps);
}

Grid OperationEngine::set_grid(const Fields &fields) {
    require_fields(fields, {"cols", "rows", "cell", "gap"},
                   {"cols", "rows", "cell", "gap"});
    grid = build_grid(fields);
    return grid;
}
