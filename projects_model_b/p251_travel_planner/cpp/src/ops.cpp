#include "common.hpp"

namespace engine {

namespace {

const Lines CREATE_KEYS{"id", "from", "to", "mode", "distance", "budget", "priority"};
const Lines UPDATE_KEYS{"id", "from", "to", "mode", "distance", "budget", "priority"};

std::string ok_line(const char *prefix, const Route &route) {
    return std::string(prefix) + describe(route);
}

}  // namespace

Lines apply_create(Engine &engine, const Fields &fields) {
    allow_only(fields, CREATE_KEYS);
    require_keys(fields, {"id", "from", "to", "mode", "distance", "budget"});
    std::string id = read_id(fields, "id");
    std::string origin = read_code(fields, "from");
    std::string dest = read_code(fields, "to");
    Mode mode = read_mode(fields, "mode");
    i64 distance = read_int(fields, "distance", 0, MAX_DISTANCE, true, 0);
    i64 budget = read_int(fields, "budget", 0, MAX_BUDGET, true, 0);
    i64 priority = read_int(fields, "priority", 0, MAX_PRIORITY, false, 50);
    Route route = build_route(id, origin, dest, mode, distance, budget, priority);
    if (engine.reg.has(id)) {
        fail("DUPLICATE");
    }
    engine.journal.push(engine.reg);
    engine.reg.add(route);
    return Lines{ok_line("OK ROUTE ", route)};
}

Lines apply_update(Engine &engine, const Fields &fields) {
    allow_only(fields, UPDATE_KEYS);
    std::string id = read_id(fields, "id");
    const Route &current = engine.reg.get(id);
    if (fields.size() == 1) {
        fail("ARG");
    }
    std::string origin = current.origin;
    std::string dest = current.dest;
    optional_code(fields, "from", origin);
    optional_code(fields, "to", dest);
    Mode mode = current.mode;
    optional_mode(fields, "mode", mode);
    i64 distance = read_int(fields, "distance", 0, MAX_DISTANCE, false, current.distance);
    i64 budget = read_int(fields, "budget", 0, MAX_BUDGET, false, current.budget);
    i64 priority = read_int(fields, "priority", 0, MAX_PRIORITY, false, current.priority);
    Route candidate = build_route(id, origin, dest, mode, distance, budget, priority);
    engine.journal.push(engine.reg);
    engine.reg.replace(candidate);
    return Lines{ok_line("OK UPDATE ", candidate)};
}

Lines apply_remove(Engine &engine, const Fields &fields) {
    allow_only(fields, {"id"});
    std::string id = read_id(fields, "id");
    engine.reg.get(id);
    engine.journal.push(engine.reg);
    engine.reg.remove(id);
    return Lines{"OK REMOVE id=" + id};
}

Lines apply_rollback(Engine &engine, const Fields &fields) {
    allow_only(fields, {"steps"});
    i64 steps = read_int(fields, "steps", 1, HISTORY_CAP, false, 1);
    std::size_t undone = engine.journal.restore(engine.reg, static_cast<std::size_t>(steps));
    return Lines{"OK ROLLBACK steps=" + std::to_string(undone) +
                 " restored=" + std::to_string(engine.reg.size())};
}

}  // namespace engine
