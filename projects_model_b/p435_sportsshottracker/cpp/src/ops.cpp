#include "common.hpp"

namespace engine {
using namespace std;

namespace {

const i64 kAlertMinAttempts = 5;
const i64 kHotAccBps = 4000;
const i64 kColdAccBps = 3500;
const i64 kStreakLength = 3;

Status need_int(const Args &args, const string &key, i64 low, i64 high, i64 &out) {
    string raw;
    Status status = fetch(args, key, raw);
    if (status != Status::Ok) {
        return status;
    }
    return decode_int(raw, low, high, out);
}

Status need_id(const Args &args, const string &key, string &out) {
    string raw;
    Status status = fetch(args, key, raw);
    if (status != Status::Ok) {
        return status;
    }
    return decode_id(raw, out);
}

Status need_choice(const Args &args, const string &key, const vector<string> &allowed, string &out) {
    string raw;
    Status status = fetch(args, key, raw);
    if (status != Status::Ok) {
        return status;
    }
    return decode_choice(raw, allowed, out);
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::store() {
    return registry_;
}

Status OperationEngine::register_athlete(const Args &args, RegisterResult &out) {
    Status status = check_keys(args, {"id", "name", "sport"});
    if (status != Status::Ok) {
        return status;
    }
    status = need_id(args, "id", out.id);
    if (status != Status::Ok) {
        return status;
    }
    status = need_id(args, "name", out.name);
    if (status != Status::Ok) {
        return status;
    }
    status = need_choice(args, "sport", sport_values(), out.sport);
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.has_athlete(out.id)) {
        return Status::DupId;
    }
    journal_.record("REGISTER", registry_.snapshot());
    Athlete athlete;
    athlete.id = out.id;
    athlete.name = out.name;
    athlete.sport = out.sport;
    registry_.add_athlete(athlete);
    return Status::Ok;
}

Status OperationEngine::log_shot(const Args &args, LogResult &out) {
    Status status = check_keys(args, {"shot", "athlete", "type", "dist", "outcome"});
    if (status != Status::Ok) {
        return status;
    }
    status = need_int(args, "shot", 1, 1000000, out.shot);
    if (status != Status::Ok) {
        return status;
    }
    status = need_id(args, "athlete", out.athlete);
    if (status != Status::Ok) {
        return status;
    }
    string shot_type;
    status = need_choice(args, "type", shot_type_values(), shot_type);
    if (status != Status::Ok) {
        return status;
    }
    status = need_int(args, "dist", 0, 9999, out.dist);
    if (status != Status::Ok) {
        return status;
    }
    status = need_choice(args, "outcome", outcome_values(), out.outcome);
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.get_shot(out.shot) != nullptr) {
        return Status::DupShot;
    }
    if (!registry_.has_athlete(out.athlete)) {
        return Status::NoAthlete;
    }
    journal_.record("LOG", registry_.snapshot());
    Shot shot;
    shot.shot_id = out.shot;
    shot.athlete_id = out.athlete;
    shot.shot_type = shot_type;
    shot.dist = out.dist;
    shot.outcome = out.outcome;
    registry_.add_shot(shot);
    return Status::Ok;
}

Status OperationEngine::update_shot(const Args &args, UpdateResult &out) {
    Status status = check_keys(args, {"shot", "dist", "outcome"});
    if (status != Status::Ok) {
        return status;
    }
    status = need_int(args, "shot", 1, 1000000, out.shot);
    if (status != Status::Ok) {
        return status;
    }
    const Shot *shot = registry_.get_shot(out.shot);
    if (shot == nullptr) {
        return Status::NoShot;
    }
    const bool has_dist = args.find("dist") != args.end();
    const bool has_outcome = args.find("outcome") != args.end();
    if (!has_dist && !has_outcome) {
        return Status::BadArg;
    }
    const string athlete_id = shot->athlete_id;
    const string shot_type = shot->shot_type;
    out.dist = shot->dist;
    out.outcome = shot->outcome;
    if (has_dist) {
        status = need_int(args, "dist", 0, 9999, out.dist);
        if (status != Status::Ok) {
            return status;
        }
    }
    if (has_outcome) {
        status = need_choice(args, "outcome", outcome_values(), out.outcome);
        if (status != Status::Ok) {
            return status;
        }
    }
    journal_.record("UPDATE", registry_.snapshot());
    Shot next;
    next.shot_id = out.shot;
    next.athlete_id = athlete_id;
    next.shot_type = shot_type;
    next.dist = out.dist;
    next.outcome = out.outcome;
    return registry_.replace_shot(next);
}

Status OperationEngine::remove_shot(const Args &args, RemoveResult &out) {
    Status status = check_keys(args, {"shot"});
    if (status != Status::Ok) {
        return status;
    }
    status = need_int(args, "shot", 1, 1000000, out.shot);
    if (status != Status::Ok) {
        return status;
    }
    const Shot *shot = registry_.get_shot(out.shot);
    if (shot == nullptr) {
        return Status::NoShot;
    }
    out.athlete = shot->athlete_id;
    journal_.record("REMOVE", registry_.snapshot());
    Shot removed;
    if (!registry_.remove_shot(out.shot, removed)) {
        return Status::NoShot;
    }
    return Status::Ok;
}

Status OperationEngine::rollback(const Args &args, RollbackResult &out) {
    Status status = check_keys(args, {"steps"});
    if (status != Status::Ok) {
        return status;
    }
    i64 steps = 0;
    status = need_int(args, "steps", 1, 64, steps);
    if (status != Status::Ok) {
        return status;
    }
    return journal_.rollback(steps, registry_, out);
}

string OperationEngine::alert_for(const string &athlete_id) const {
    const vector<Shot> shots = registry_.shots_for(athlete_id);
    const i64 attempts = static_cast<i64>(shots.size());
    if (attempts < kAlertMinAttempts) {
        return "none";
    }
    i64 made = 0;
    for (size_t idx = 0; idx < shots.size(); ++idx) {
        if (is_made(shots[idx])) {
            ++made;
        }
    }
    const i64 acc_bps = made * 10000 / attempts;
    i64 streak = 0;
    for (size_t idx = shots.size(); idx > 0; --idx) {
        if (!is_made(shots[idx - 1])) {
            break;
        }
        ++streak;
    }
    if (streak >= kStreakLength && acc_bps >= kHotAccBps) {
        return "HOT_STREAK";
    }
    if (acc_bps < kColdAccBps) {
        return "COLD";
    }
    return "none";
}

}  // namespace engine
