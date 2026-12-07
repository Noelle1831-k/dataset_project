#include "common.hpp"

using namespace std;
using namespace engine;

Outcome Engine::init(const FieldSet& fields) {
    string error;
    if (!exactKeys(fields, {"track"}, {}, error)) {
        return fail(error);
    }
    i64 track = 0;
    if (!decodeInt(fields.at("track"), 200, 2000, track)) {
        return fail("BAD_ARG");
    }
    registry.clear();
    journal.clear();
    world.track = track;
    world.initialized = true;
    journal.record(registry);
    return accept({"OK INIT track=" + to_string(track)});
}

Outcome Engine::registerRacer(const FieldSet& fields) {
    string error;
    if (!exactKeys(fields, {"id", "accel", "top", "grip"}, {}, error)) {
        return fail(error);
    }
    string ident;
    if (!decodeId(fields.at("id"), ident)) {
        return fail("BAD_ARG");
    }
    i64 accel = 0;
    i64 top = 0;
    i64 grip = 0;
    if (!decodeInt(fields.at("accel"), 1, 100, accel) ||
        !decodeInt(fields.at("top"), 100, 400, top) ||
        !decodeInt(fields.at("grip"), 1, 100, grip)) {
        return fail("BAD_ARG");
    }
    if (registry.get(ident) != nullptr) {
        return fail("DUPLICATE_ID");
    }
    Racer racer;
    racer.ident = ident;
    racer.accel = accel;
    racer.top = top;
    racer.grip = grip;
    if (!registry.add(racer)) {
        return fail("CAPACITY");
    }
    journal.record(registry);
    return accept({"OK REGISTER id=" + ident + " class=" + classify(accel, top, grip)});
}

Outcome Engine::loadout(const FieldSet& fields) {
    string error;
    if (!exactKeys(fields, {"id", "nitro"}, {}, error)) {
        return fail(error);
    }
    string ident;
    if (!decodeId(fields.at("id"), ident)) {
        return fail("BAD_ARG");
    }
    i64 nitro = 0;
    if (!decodeInt(fields.at("nitro"), 0, MAX_NITRO, nitro)) {
        return fail("BAD_ARG");
    }
    Racer* racer = registry.get(ident);
    if (racer == nullptr) {
        return fail("NOT_FOUND");
    }
    racer->nitro = nitro;
    journal.record(registry);
    return accept({"OK LOADOUT id=" + ident + " nitro=" + to_string(nitro)});
}

Outcome Engine::run(const FieldSet& fields) {
    string error;
    if (!exactKeys(fields, {"id"}, {}, error)) {
        return fail(error);
    }
    string ident;
    if (!decodeId(fields.at("id"), ident)) {
        return fail("BAD_ARG");
    }
    Racer* racer = registry.get(ident);
    if (racer == nullptr) {
        return fail("NOT_FOUND");
    }
    i64 previousBest = racer->best;
    pair<i64, i64> outcome = registerRun(*racer, world.track);
    journal.record(registry);
    vector<string> lines;
    lines.push_back("OK RUN id=" + ident + " ticks=" + to_string(outcome.first) +
                    " score=" + to_string(outcome.second) +
                    " best=" + to_string(racer->best));
    bool improved = previousBest < 0 || outcome.first < previousBest;
    if (improved) {
        lines.push_back("ALERT id=" + ident + " kind=RECORD_PACE");
    } else if (racer->nitro > 0) {
        lines.push_back("ALERT id=" + ident + " kind=NITRO_BURN");
    }
    return accept(lines);
}

Outcome Engine::rollback(const FieldSet& fields) {
    string error;
    if (!exactKeys(fields, {"steps"}, {}, error)) {
        return fail(error);
    }
    i64 steps = 0;
    if (!decodeInt(fields.at("steps"), 1, 64, steps)) {
        return fail("BAD_ARG");
    }
    if (!journal.rollback(registry, steps)) {
        return fail("ROLLBACK_EMPTY");
    }
    return accept({"OK ROLLBACK steps=" + to_string(steps) +
                   " racers=" + to_string(registry.count())});
}

Outcome Engine::leaderboard(const FieldSet& fields) {
    string error;
    if (!exactKeys(fields, {}, {"limit", "min_top"}, error)) {
        return fail(error);
    }
    string limitRaw = fields.has("limit") ? fields.at("limit") : "10";
    i64 limit = 0;
    if (!decodeInt(limitRaw, 1, 64, limit)) {
        return fail("BAD_ARG");
    }
    bool hasMinTop = fields.has("min_top");
    i64 minTop = 0;
    if (hasMinTop && !decodeInt(fields.at("min_top"), 100, 400, minTop)) {
        return fail("BAD_ARG");
    }
    vector<Racer> ranked = rankRacers(registry.racers(), limit, hasMinTop, minTop);
    if (ranked.empty()) {
        return fail("EMPTY");
    }
    vector<string> lines;
    lines.push_back(summary(ranked));
    vector<string> rows = rankLines(ranked);
    for (const string& row : rows) {
        lines.push_back(row);
    }
    return accept(lines);
}

Outcome Engine::execute(const string& command, const FieldSet& fields) {
    if (command == "INIT") {
        return init(fields);
    }
    if (command == "REGISTER") {
        return registerRacer(fields);
    }
    if (command == "LOADOUT") {
        return loadout(fields);
    }
    if (command == "RUN") {
        return run(fields);
    }
    if (command == "ROLLBACK") {
        return rollback(fields);
    }
    if (command == "LEADERBOARD") {
        return leaderboard(fields);
    }
    return fail("UNKNOWN_CMD");
}
