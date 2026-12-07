#include "common.hpp"
using namespace std;
using namespace engine;

void Engine::record() {
    journal.record(registry.snapshot(), Meta{steps, time});
}

Body Engine::register_body(const Body &body) {
    registry.ensure_new(body.ident);
    record();
    registry.add(body);
    return body;
}

Body Engine::update(const string &ident, const map<string, i64> &changes) {
    Body revised = update_body(registry.get(ident), changes);
    record();
    registry.replace(revised);
    return revised;
}

Body Engine::remove(const string &ident) {
    Body current = registry.get(ident);
    record();
    registry.remove(ident);
    return current;
}

i64 Engine::step(i64 ticks, i64 gravity) {
    vector<Body> advanced;
    for (const Body &body : registry.all()) {
        i64 next_v = body.v + gravity * ticks;
        i64 next_x = body.x + body.v * ticks + gravity * ticks * (ticks + 1) / 2;
        check_evolved(next_x, next_v);
        Body copy = body;
        copy.x = next_x;
        copy.v = next_v;
        advanced.push_back(copy);
    }
    record();
    for (const Body &body : advanced) registry.replace(body);
    steps += 1;
    time += ticks;
    return registry.count();
}

i64 Engine::rollback(i64 count) {
    JournalEntry entry = journal.rewind(count);
    registry.restore(entry.bodies);
    steps = entry.meta.steps;
    time = entry.meta.time;
    return registry.count();
}

i64 Engine::history_size() const {
    return journal.size();
}
