#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(const Registry& source, const Config& settings,
                                 Journal& history)
    : repo(source), config(settings), journal_(history) {}

Lines OperationEngine::define(const Fields& fields) {
    auto ident = as_word(fields, "id").value();
    auto sound = as_choice(fields, "sound", {"kick", "snare", "hat", "clap", "tom"});
    auto steps = as_int(fields, "steps", 8, 64).value();
    auto velocity = as_int(fields, "velocity", 1, 127, false);
    Pattern pattern = build_pattern(ident, sound, steps, velocity ? *velocity : 100);
    repo.add(pattern);
    repo.record_change();
    journal_.record(repo, config, "DEFINE " + ident);
    return {"OK DEFINE id=" + ident + " sound=" + sound + " steps=" + to_string(steps)};
}

Lines OperationEngine::place(const Fields& fields) {
    const string ident = as_word(fields, "id").value();
    Pattern& pattern = repo.get(ident);
    const i64 step = validated_step(pattern, as_int(fields, "step", 0, pattern.steps - 1).value());
    auto supplied = as_int(fields, "velocity", 1, 127, false);
    const i64 velocity = supplied ? *supplied : pattern.default_velocity;
    const i64 before = pattern.hits();
    pattern.place(step, velocity);
    const i64 threshold = (pattern.steps + 1) / 2;
    repo.record_change();
    repo.record_placement();
    journal_.record(repo, config, "PLACE " + ident);
    Lines lines = {
        "OK PLACE id=" + ident + " step=" + to_string(step) + " velocity=" +
        to_string(velocity) + " hits=" + to_string(pattern.hits()),
    };
    if (before < threshold && threshold <= pattern.hits()) {
        lines.push_back("ALERT DENSE id=" + ident + " hits=" + to_string(pattern.hits()) +
                        " threshold=" + to_string(threshold));
    }
    return lines;
}

Lines OperationEngine::remove(const Fields& fields) {
    const string ident = as_word(fields, "id").value();
    Pattern& pattern = repo.get(ident);
    const i64 step = validated_step(pattern, as_int(fields, "step", 0, pattern.steps - 1).value());
    pattern.clear(step);
    repo.record_change();
    journal_.record(repo, config, "REMOVE " + ident);
    return {"OK REMOVE id=" + ident + " step=" + to_string(step) +
            " hits=" + to_string(pattern.hits())};
}

Lines OperationEngine::configure(const Fields& fields) {
    Config next;
    next.bpm = as_int(fields, "bpm", 40, 240).value();
    next.swing = as_int(fields, "swing", 0, 100).value();
    next.quantize = as_int(fields, "quantize", 0, 8).value();
    if (next.quantize != 0 && next.quantize != 1 && next.quantize != 2 &&
        next.quantize != 4 && next.quantize != 8) {
        throw InputError("BAD_CHOICE", "invalid quantize");
    }
    config = next;
    repo.record_change();
    journal_.record(repo, config, "CONFIG");
    return {"OK CONFIG " + next.render()};
}

Lines OperationEngine::rollback(const Fields& fields) {
    const i64 count = as_int(fields, "count", 0, 100000).value();
    auto restored = journal_.rollback(count);
    if (!restored) {
        return {"OK ROLLBACK count=0 history=" + to_string(journal_.depth())};
    }
    repo = restored->repo;
    config = restored->config;
    return {"OK ROLLBACK count=" + to_string(count) + " history=" +
            to_string(journal_.depth())};
}
