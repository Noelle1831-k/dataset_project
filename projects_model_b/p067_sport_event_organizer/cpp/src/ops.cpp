#include "common.hpp"

namespace engine {

namespace {

using Pairs = std::map<std::string, std::string>;

Outcome fail(Status status) {
    Outcome out;
    out.status = status;
    return out;
}

Outcome ok_line(std::string line) {
    Outcome out;
    out.lines.push_back(std::move(line));
    return out;
}

Outcome ok_lines(std::vector<std::string> lines) {
    Outcome out;
    out.lines = std::move(lines);
    return out;
}

const std::string &value_of(const Pairs &pairs, const char *key) {
    return pairs.find(key)->second;
}

bool has_key(const Pairs &pairs, const char *key) {
    return pairs.find(key) != pairs.end();
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : reg_(registry), journal_(journal) {}

Outcome OperationEngine::handle_event(const Pairs &pairs) {
    static const std::vector<std::string> keys = {"id", "sport", "capacity", "fee"};
    if (!keys_ok(pairs, keys, keys)) {
        return fail(Status::BadArg);
    }
    std::string eid;
    std::string sport;
    i64 capacity = 0;
    i64 fee = 0;
    if (!decode_id(value_of(pairs, "id"), 16, eid) ||
        !decode_enum(value_of(pairs, "sport"), sport_codes(), sport) ||
        !decode_int(value_of(pairs, "capacity"), 1, MAX_SEED, capacity) ||
        !decode_int(value_of(pairs, "fee"), 0, 100000, fee)) {
        return fail(Status::BadArg);
    }
    if (static_cast<i64>(reg_.events.size()) >= MAX_EVENTS) {
        return fail(Status::Limit);
    }
    if (reg_.find_event(eid) != nullptr) {
        return fail(Status::Dup);
    }
    Event ev;
    ev.eid = eid;
    ev.sport = sport;
    ev.capacity = capacity;
    ev.fee = fee;
    reg_.events.push_back(ev);
    return ok_line("OK EVENT id=" + eid + " sport=" + sport +
                   " capacity=" + std::to_string(capacity) + " fee=" + std::to_string(fee) +
                   " status=" + event_status(0, capacity, 0));
}

Outcome OperationEngine::handle_team(const Pairs &pairs) {
    static const std::vector<std::string> keys = {"event", "team", "seed"};
    if (!keys_ok(pairs, keys, keys)) {
        return fail(Status::BadArg);
    }
    std::string eid;
    std::string tid;
    i64 seed = 0;
    if (!decode_id(value_of(pairs, "event"), 16, eid) ||
        !decode_id(value_of(pairs, "team"), 16, tid) ||
        !decode_int(value_of(pairs, "seed"), 1, MAX_SEED, seed)) {
        return fail(Status::BadArg);
    }
    Event *ev = reg_.find_event(eid);
    if (ev == nullptr) {
        return fail(Status::NotFound);
    }
    std::vector<Team *> roster = reg_.teams_of(eid);
    if (static_cast<i64>(roster.size()) >= ev->capacity) {
        return fail(Status::Limit);
    }
    if (seed < 1 || seed > ev->capacity) {
        return fail(Status::BadArg);
    }
    if (reg_.find_team(eid, tid) != nullptr) {
        return fail(Status::Dup);
    }
    for (const Team *member : roster) {
        if (member->seed == seed) {
            return fail(Status::Dup);
        }
    }
    Team tm;
    tm.event = eid;
    tm.tid = tid;
    tm.seed = seed;
    reg_.teams.push_back(tm);
    const i64 count = static_cast<i64>(roster.size()) + 1;
    return ok_line("OK TEAM event=" + eid + " team=" + tid + " seed=" + std::to_string(seed) +
                   " count=" + std::to_string(count) +
                   " status=" + event_status(count, ev->capacity, reg_.final_count(eid)));
}

Outcome OperationEngine::handle_ref(const Pairs &pairs) {
    static const std::vector<std::string> keys = {"event", "ref", "grade"};
    if (!keys_ok(pairs, keys, keys)) {
        return fail(Status::BadArg);
    }
    std::string eid;
    std::string rid;
    i64 grade = 0;
    if (!decode_id(value_of(pairs, "event"), 16, eid) ||
        !decode_id(value_of(pairs, "ref"), 16, rid) ||
        !decode_int(value_of(pairs, "grade"), 1, 5, grade)) {
        return fail(Status::BadArg);
    }
    if (reg_.find_event(eid) == nullptr) {
        return fail(Status::NotFound);
    }
    const i64 crew = static_cast<i64>(reg_.refs_of(eid).size());
    if (crew >= MAX_REFS) {
        return fail(Status::Limit);
    }
    if (reg_.find_ref(eid, rid) != nullptr) {
        return fail(Status::Dup);
    }
    Referee rf;
    rf.event = eid;
    rf.rid = rid;
    rf.grade = grade;
    reg_.refs.push_back(rf);
    return ok_line("OK REF event=" + eid + " ref=" + rid + " grade=" + std::to_string(grade) +
                   " refs=" + std::to_string(crew + 1));
}

Outcome OperationEngine::handle_fixture(const Pairs &pairs) {
    static const std::vector<std::string> keys = {
        "event", "fixture", "home", "away", "ref", "slot",
    };
    if (!keys_ok(pairs, keys, keys)) {
        return fail(Status::BadArg);
    }
    std::string eid;
    std::string fid;
    std::string home;
    std::string away;
    std::string rid;
    i64 slot = 0;
    if (!decode_id(value_of(pairs, "event"), 16, eid) ||
        !decode_id(value_of(pairs, "fixture"), 16, fid) ||
        !decode_id(value_of(pairs, "home"), 16, home) ||
        !decode_id(value_of(pairs, "away"), 16, away) ||
        !decode_id(value_of(pairs, "ref"), 16, rid) ||
        !decode_int(value_of(pairs, "slot"), 1, MAX_SLOT, slot)) {
        return fail(Status::BadArg);
    }
    if (reg_.find_event(eid) == nullptr) {
        return fail(Status::NotFound);
    }
    if (reg_.find_team(eid, home) == nullptr) {
        return fail(Status::NotFound);
    }
    if (reg_.find_team(eid, away) == nullptr) {
        return fail(Status::NotFound);
    }
    if (home == away) {
        return fail(Status::BadArg);
    }
    if (reg_.find_ref(eid, rid) == nullptr) {
        return fail(Status::NotFound);
    }
    std::vector<Fixture *> fixtures = reg_.fixtures_of(eid);
    if (static_cast<i64>(fixtures.size()) >= MAX_FIXTURES) {
        return fail(Status::Limit);
    }
    if (reg_.find_fixture(fid) != nullptr) {
        return fail(Status::Dup);
    }
    for (const Fixture *existing : fixtures) {
        if (existing->slot == slot) {
            return fail(Status::Dup);
        }
    }
    Fixture fx;
    fx.event = eid;
    fx.fid = fid;
    fx.home = home;
    fx.away = away;
    fx.ref = rid;
    fx.slot = slot;
    reg_.fixtures.push_back(fx);
    return ok_line("OK FIXTURE event=" + eid + " fixture=" + fid + " home=" + home +
                   " away=" + away + " ref=" + rid + " slot=" + std::to_string(slot) +
                   " fixtures=" + std::to_string(static_cast<i64>(fixtures.size()) + 1));
}

Outcome OperationEngine::handle_play(const Pairs &pairs) {
    static const std::vector<std::string> keys = {"fixture", "home_score", "away_score"};
    if (!keys_ok(pairs, keys, keys)) {
        return fail(Status::BadArg);
    }
    std::string fid;
    i64 home_score = 0;
    i64 away_score = 0;
    if (!decode_id(value_of(pairs, "fixture"), 16, fid) ||
        !decode_int(value_of(pairs, "home_score"), 0, MAX_SCORE, home_score) ||
        !decode_int(value_of(pairs, "away_score"), 0, MAX_SCORE, away_score)) {
        return fail(Status::BadArg);
    }
    Fixture *fx = reg_.find_fixture(fid);
    if (fx == nullptr) {
        return fail(Status::NotFound);
    }
    if (fx->status != FIX_SCHED) {
        return fail(Status::State);
    }
    fx->status = FIX_FINAL;
    fx->home_score = home_score;
    fx->away_score = away_score;
    Team *home = reg_.find_team(fx->event, fx->home);
    Team *away = reg_.find_team(fx->event, fx->away);
    home->played += 1;
    away->played += 1;
    home->goals_for += home_score;
    home->goals_against += away_score;
    away->goals_for += away_score;
    away->goals_against += home_score;
    const std::string result = score_result(home_score, away_score);
    if (result == RESULT_HOME) {
        home->wins += 1;
        away->losses += 1;
        home->points += 3;
    } else if (result == RESULT_DRAW) {
        home->draws += 1;
        away->draws += 1;
        home->points += 1;
        away->points += 1;
    } else {
        away->wins += 1;
        home->losses += 1;
        away->points += 3;
    }
    return ok_line("OK PLAY fixture=" + fid + " home=" + fx->home + " away=" + fx->away +
                   " hs=" + std::to_string(home_score) + " as=" + std::to_string(away_score) +
                   " result=" + result);
}

Outcome OperationEngine::handle_rollback(const Pairs &pairs) {
    static const std::vector<std::string> keys = {"n"};
    if (!keys_ok(pairs, keys, keys)) {
        return fail(Status::BadArg);
    }
    i64 count = 0;
    if (!decode_int(value_of(pairs, "n"), 1, 99, count)) {
        return fail(Status::BadArg);
    }
    const RollbackResult result = journal_.rollback(count);
    if (result.has_snapshot) {
        reg_.restore(result.snapshot);
    }
    return ok_line("OK ROLLBACK n=" + std::to_string(result.actual) +
                   " depth=" + std::to_string(journal_.depth()));
}

Outcome OperationEngine::handle_report(const Pairs &pairs) {
    static const std::vector<std::string> allowed = {"kind", "event", "sport", "status", "k"};
    static const std::vector<std::string> required = {"kind"};
    if (!keys_ok(pairs, allowed, required)) {
        return fail(Status::BadArg);
    }
    static const std::vector<std::string> kinds = {"EVENT", "TABLE", "STATS", "FILTER", "TOP"};
    std::string kind;
    if (!decode_enum(value_of(pairs, "kind"), kinds, kind)) {
        return fail(Status::BadArg);
    }
    if (kind == "EVENT" || kind == "TABLE") {
        static const std::vector<std::string> event_keys = {"kind", "event"};
        if (!keys_ok(pairs, event_keys, event_keys)) {
            return fail(Status::BadArg);
        }
        std::string eid;
        if (!decode_id(value_of(pairs, "event"), 16, eid)) {
            return fail(Status::BadArg);
        }
        Event *ev = reg_.find_event(eid);
        if (ev == nullptr) {
            return fail(Status::NotFound);
        }
        if (kind == "EVENT") {
            return ok_line(event_line(reg_, *ev));
        }
        return ok_lines(table_lines(reg_, *ev));
    }
    if (kind == "STATS") {
        static const std::vector<std::string> stats_keys = {"kind"};
        if (!keys_ok(pairs, stats_keys, stats_keys)) {
            return fail(Status::BadArg);
        }
        return ok_line(stats_line(reg_));
    }
    if (kind == "FILTER") {
        static const std::vector<std::string> filter_keys = {"kind", "sport", "status"};
        if (!keys_ok(pairs, filter_keys, required)) {
            return fail(Status::BadArg);
        }
        std::string sport;
        std::string status;
        bool has_sport = false;
        bool has_status = false;
        if (has_key(pairs, "sport")) {
            if (!decode_enum(value_of(pairs, "sport"), sport_codes(), sport)) {
                return fail(Status::BadArg);
            }
            has_sport = true;
        }
        if (has_key(pairs, "status")) {
            if (!decode_enum(value_of(pairs, "status"), status_codes(), status)) {
                return fail(Status::BadArg);
            }
            has_status = true;
        }
        return ok_lines(filter_lines(reg_, has_sport ? &sport : nullptr,
                                     has_status ? &status : nullptr));
    }
    static const std::vector<std::string> top_keys = {"kind", "event", "k"};
    static const std::vector<std::string> top_required = {"kind", "event"};
    if (!keys_ok(pairs, top_keys, top_required)) {
        return fail(Status::BadArg);
    }
    std::string eid;
    if (!decode_id(value_of(pairs, "event"), 16, eid)) {
        return fail(Status::BadArg);
    }
    i64 k = 0;
    const std::string raw_k = has_key(pairs, "k") ? value_of(pairs, "k") : std::string("3");
    if (!decode_int(raw_k, 1, 32, k)) {
        return fail(Status::BadArg);
    }
    Event *ev = reg_.find_event(eid);
    if (ev == nullptr) {
        return fail(Status::NotFound);
    }
    return ok_lines(top_lines(reg_, *ev, k));
}

std::vector<std::string> OperationEngine::execute(const std::string &command, const Pairs &pairs) {
    using Handler = Outcome (OperationEngine::*)(const Pairs &);
    static const std::unordered_map<std::string, Handler> handlers = {
        {"EVENT", &OperationEngine::handle_event},
        {"TEAM", &OperationEngine::handle_team},
        {"REF", &OperationEngine::handle_ref},
        {"FIXTURE", &OperationEngine::handle_fixture},
        {"PLAY", &OperationEngine::handle_play},
        {"ROLLBACK", &OperationEngine::handle_rollback},
        {"REPORT", &OperationEngine::handle_report},
    };
    auto handler = handlers.find(command);
    if (handler == handlers.end()) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    const bool mutating = command == "EVENT" || command == "TEAM" || command == "REF" ||
                          command == "FIXTURE" || command == "PLAY";
    Snapshot before;
    if (mutating) {
        before = reg_.snapshot();
    }
    const Outcome outcome = (this->*(handler->second))(pairs);
    if (outcome.status != Status::Ok) {
        return std::vector<std::string>{std::string("ERR ") + status_code(outcome.status)};
    }
    if (mutating) {
        journal_.push(before);
    }
    return outcome.lines;
}

}  // namespace engine
