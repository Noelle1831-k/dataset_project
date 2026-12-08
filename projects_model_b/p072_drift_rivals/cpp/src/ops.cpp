#include "common.hpp"

using namespace std;
using namespace engine;

string Engine::add_rival(const Options &options) {
    Rival rival = make_rival(options);
    Snapshot before = registry.snapshot();
    registry.add(rival);
    journal.record(before, "REGISTER");
    return "OK REGISTER id=" + rival.id + " car=" + rival.car
        + " power=" + to_string(rival.power) + " control=" + to_string(rival.control);
}

string Engine::record_run(const Options &options) {
    RunArgs args = parse_run(options);
    Rival &rival = registry.find(args.id);
    Snapshot before = registry.snapshot();
    i64 score = note_run(rival, args.points, args.combo, args.clean);
    journal.record(before, "RUN");
    return "OK RUN id=" + rival.id + " score=" + to_string(score)
        + " total=" + to_string(rival.total) + " best=" + to_string(rival.best)
        + " runs=" + to_string(rival.runs);
}

string Engine::update_rival(const Options &options) {
    UpdateArgs args = parse_update(options);
    Rival &rival = registry.find(args.id);
    Snapshot before = registry.snapshot();
    if (args.field == "power") rival.power = args.value;
    else rival.control = args.value;
    journal.record(before, "UPDATE");
    return "OK UPDATE id=" + args.id + " field=" + args.field
        + " value=" + to_string(args.value);
}

string Engine::remove_rival(const Options &options) {
    require_exact(options, {"id"});
    const string &id = options.at("id");
    registry.find(id);
    Snapshot before = registry.snapshot();
    registry.remove(id);
    journal.record(before, "REMOVE");
    return "OK REMOVE id=" + id;
}

string Engine::rollback(const Options &options) {
    require_exact(options, {"n"});
    i64 steps = parse_integer(options.at("n"), 1, 100000);
    if (!journal.has_history()) throw CommandError("EMPTY");
    optional<Snapshot> target = journal.rewind(steps);
    if (!target.has_value()) throw CommandError("EMPTY");
    registry.restore(*target);
    return "OK ROLLBACK steps=" + to_string(steps)
        + " rivals=" + to_string(registry.size());
}
