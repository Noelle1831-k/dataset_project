#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> failure(const string &code) {
    return vector<string>{"ERR " + code};
}
}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

Journal &OperationEngine::journal() {
    return journal_;
}

vector<string> OperationEngine::handle_register(const Args &args) {
    if (!has_shape(args, {"team"})) {
        return failure("ARG");
    }
    Team team;
    if (!make_team(args.at("team"), team)) {
        return failure("ARG");
    }
    const Status status = registry_.add(team);
    if (status == Status::Limit) {
        return failure("LIMIT");
    }
    if (status != Status::Ok) {
        return failure("DOMAIN");
    }
    return vector<string>{"OK REGISTER team=" + team.team};
}

vector<string> OperationEngine::handle_update(const Args &args) {
    if (!has_shape(args, {"team", "delta", "ticks"})) {
        return failure("ARG");
    }
    const string &team_id = args.at("team");
    Team probe;
    if (!make_team(team_id, probe)) {
        return failure("ARG");
    }
    i64 delta = 0;
    i64 ticks = 0;
    if (!parse_int(args.at("delta"), -MAX_DELTA, MAX_DELTA, delta) ||
        !parse_int(args.at("ticks"), 0, MAX_TICK_STEP, ticks)) {
        return failure("ARG");
    }
    Team *team = registry_.get(team_id);
    if (team == nullptr) {
        return vector<string>{"ERR NOT_FOUND team=" + team_id};
    }
    if (!journal_.has_capacity()) {
        return failure("LIMIT");
    }
    const Snapshot saved = journal_.capture(*team);
    if (apply_update(*team, delta, ticks) != Status::Ok) {
        return failure("DOMAIN");
    }
    journal_.append(saved);
    return vector<string>{"OK UPDATE team=" + team_id + " score=" +
                          to_string(team->score) + " ticks=" + to_string(team->ticks)};
}

vector<string> OperationEngine::handle_rollback(const Args &args) {
    if (!has_shape(args, {"steps"})) {
        return failure("ARG");
    }
    i64 steps = 0;
    if (!parse_int(args.at("steps"), 0, MAX_STEPS, steps)) {
        return failure("ARG");
    }
    i64 count = 0;
    const Status status = journal_.rollback(registry_, steps, count);
    if (status != Status::Ok) {
        return vector<string>{"ERR EMPTY history=" + to_string(count)};
    }
    return vector<string>{"OK ROLLBACK restored=" + to_string(count) +
                          " history=" + to_string(journal_.history())};
}
