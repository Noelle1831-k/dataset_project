#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> TRACKS = {"city", "desert", "alpine"};
const vector<string> VEHICLES = {"bolt", "comet", "titan"};
const vector<string> REGISTER_KEYS = {"id", "track", "vehicle", "skill", "fuel", "boost"};
const vector<string> TUNE_KEYS = {"id", "skill", "fuel", "boost"};

}  // namespace

void OperationEngine::capture() {
    journal_.record(registry_.snapshot(), tick_);
}

vector<string> OperationEngine::register_racer(const Params& params) {
    reject_extra(params, REGISTER_KEYS);
    require_params(params, {"id", "track", "vehicle"});
    string racer_id = parse_id(params.at("id"));
    string track = parse_choice(params.at("track"), TRACKS);
    string vehicle = parse_choice(params.at("vehicle"), VEHICLES);
    i64 skill = params.count("skill") ? parse_int(params.at("skill"), 0, 100) : 50;
    i64 fuel = params.count("fuel") ? parse_int(params.at("fuel"), 0, 1000) : 100;
    i64 boost = params.count("boost") ? parse_int(params.at("boost"), 0, 20) : 0;
    if (registry_.contains(racer_id)) {
        throw ProtocolError(Status::Duplicate);
    }
    Racer racer = make_racer(racer_id, track, vehicle, skill, fuel, boost);
    capture();
    registry_.add(racer);
    return {"OK REGISTER id=" + racer_id + " track=" + track + " vehicle=" + vehicle};
}

vector<string> OperationEngine::tune(const Params& params) {
    reject_extra(params, TUNE_KEYS);
    require_params(params, {"id"});
    string racer_id = parse_id(params.at("id"));
    i64 skill = -1;
    i64 fuel = -1;
    i64 boost = -1;
    bool has_skill = params.count("skill") != 0;
    bool has_fuel = params.count("fuel") != 0;
    bool has_boost = params.count("boost") != 0;
    if (has_skill) {
        skill = parse_int(params.at("skill"), 0, 100);
    }
    if (has_fuel) {
        fuel = parse_int(params.at("fuel"), 0, 1000);
    }
    if (has_boost) {
        boost = parse_int(params.at("boost"), 0, 20);
    }
    if (!has_skill && !has_fuel && !has_boost) {
        throw ProtocolError(Status::BadArg);
    }
    Racer* racer = registry_.get(racer_id);
    if (racer == nullptr) {
        throw ProtocolError(Status::NotFound);
    }
    capture();
    if (has_skill) {
        racer->skill = skill;
    }
    if (has_fuel) {
        racer->fuel = fuel;
    }
    if (has_boost) {
        racer->boost = boost;
    }
    ostringstream output;
    output << "OK TUNE id=" << racer_id << " skill=" << racer->skill
           << " fuel=" << racer->fuel << " boost=" << racer->boost;
    return {output.str()};
}

vector<string> OperationEngine::advance(const Params& params) {
    reject_extra(params, {"steps"});
    require_params(params, {"steps"});
    i64 steps = parse_int(params.at("steps"), 1, 100);
    if (registry_.active_count() == 0) {
        throw ProtocolError(Status::Empty);
    }
    capture();
    for (i64 step = 0; step < steps; ++step) {
        if (registry_.active_count() == 0) {
            break;
        }
        tick_ += 1;
        for (Racer* racer : registry_.all()) {
            advance_one(*racer, tick_);
        }
    }
    ostringstream output;
    output << "OK ADVANCE steps=" << steps << " tick=" << tick_
           << " active=" << registry_.active_count();
    return {output.str()};
}

vector<string> OperationEngine::remove(const Params& params) {
    reject_extra(params, {"id"});
    require_params(params, {"id"});
    string racer_id = parse_id(params.at("id"));
    if (!registry_.contains(racer_id)) {
        throw ProtocolError(Status::NotFound);
    }
    capture();
    registry_.remove(racer_id);
    return {"OK REMOVE id=" + racer_id};
}

vector<string> OperationEngine::rollback(const Params& params) {
    reject_extra(params, {"steps"});
    require_params(params, {"steps"});
    i64 steps = parse_int(params.at("steps"), 1, 50);
    if (journal_.size() == 0) {
        throw ProtocolError(Status::Empty);
    }
    if (static_cast<size_t>(steps) > journal_.size()) {
        throw ProtocolError(Status::Range);
    }
    Frame frame = journal_.restore(static_cast<size_t>(steps));
    registry_.replace(frame.racers);
    tick_ = frame.tick;
    ostringstream output;
    output << "OK ROLLBACK restored=" << steps << " tick=" << tick_;
    return {output.str()};
}
