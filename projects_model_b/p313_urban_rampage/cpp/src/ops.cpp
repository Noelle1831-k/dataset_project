#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::state_error() const {
    return registry_.ready() ? string() : "ERR STATE";
}

vector<string> OperationEngine::handle_init(const Args& args) {
    if (registry_.ready()) {
        return {"ERR STATE"};
    }
    string stray;
    if (reject_unknown(args, {"districts", "budget"}, stray)) {
        return {"ERR SYNTAX " + stray};
    }
    IntResult districts = require_int(args, "districts", 2, MAX_DISTRICTS);
    if (!districts.ok) {
        return {districts.code};
    }
    IntResult budget = require_int(args, "budget", 0, MAX_BUDGET);
    if (!budget.ok) {
        return {budget.code};
    }
    registry_.bind(build_campaign(districts.value, budget.value));
    const Campaign& camp = registry_.campaign();
    return {"OK INIT districts=" + to_string(camp.districts) + " budget=" + to_string(camp.budget) +
            " turn=" + to_string(camp.turn)};
}

vector<string> OperationEngine::handle_recruit(const Args& args) {
    string state = state_error();
    if (!state.empty()) {
        return {state};
    }
    string stray;
    if (reject_unknown(args, {"id", "skill", "stealth"}, stray)) {
        return {"ERR SYNTAX " + stray};
    }
    IdResult ident = require_id(args, "id");
    if (!ident.ok) {
        return {ident.code};
    }
    IntResult skill = require_int(args, "skill", MIN_STAT, MAX_STAT);
    if (!skill.ok) {
        return {skill.code};
    }
    IntResult stealth = require_int(args, "stealth", MIN_STAT, MAX_STAT);
    if (!stealth.ok) {
        return {stealth.code};
    }
    if (registry_.has(ident.value)) {
        return {"ERR DUPLICATE " + ident.value};
    }
    journal_.capture(registry_);
    Vigilante vig = build_vigilante(ident.value, skill.value, stealth.value);
    registry_.add(vig);
    return {"OK RECRUIT id=" + vig.vid + " skill=" + to_string(vig.skill) + " stealth=" +
            to_string(vig.stealth) + " weapon=" + to_string(vig.weapon) + " score=" +
            to_string(vig.score) + " heat=" + to_string(vig.heat)};
}

vector<string> OperationEngine::handle_deploy(const Args& args) {
    string state = state_error();
    if (!state.empty()) {
        return {state};
    }
    Campaign& camp = registry_.campaign();
    string stray;
    if (reject_unknown(args, {"id", "district", "threat"}, stray)) {
        return {"ERR SYNTAX " + stray};
    }
    IdResult ident = require_id(args, "id");
    if (!ident.ok) {
        return {ident.code};
    }
    IntResult district = require_int(args, "district", 1, camp.districts);
    if (!district.ok) {
        return {district.code};
    }
    IntResult threat = require_int(args, "threat", 1, 10);
    if (!threat.ok) {
        return {threat.code};
    }
    Vigilante* found = registry_.get(ident.value);
    if (found == nullptr) {
        return {"ERR NOTFOUND " + ident.value};
    }
    if (found->heat >= HEAT_LOCKDOWN) {
        return {"ERR ALERT " + found->vid + " heat=" + to_string(found->heat)};
    }
    journal_.capture(registry_);
    Vigilante& vig = *found;
    i64 margin = effective(vig) - threat.value * 4;
    i64 gained = 0;
    string outcome;
    if (margin > 0) {
        gained = 5 + margin * 2;
        if (threat.value >= 7) {
            gained += 4;
        }
        outcome = "WIN";
        vig.captures += 1;
        camp.budget += 12 + threat.value * 2;
        add_heat(vig, threat.value * 2);
    } else if (margin == 0) {
        gained = threat.value;
        outcome = "HOLD";
        camp.budget += 4;
        add_heat(vig, threat.value * 2);
    } else {
        i64 lost = std::min(-margin, vig.score);
        gained = -lost;
        outcome = "LOSS";
        camp.budget = std::max<i64>(0, camp.budget - std::min(camp.budget, threat.value));
        add_heat(vig, threat.value * 3);
    }
    add_score(vig, gained);
    vig.deployments += 1;
    camp.turn += 1;
    return {"OK DEPLOY id=" + vig.vid + " outcome=" + outcome + " district=" + to_string(district.value) +
            " threat=" + to_string(threat.value) + " gained=" + to_string(gained) + " score=" +
            to_string(vig.score) + " heat=" + to_string(vig.heat) + " budget=" + to_string(camp.budget) +
            " alert=" + alert_label(vig)};
}

vector<string> OperationEngine::handle_upgrade(const Args& args) {
    string state = state_error();
    if (!state.empty()) {
        return {state};
    }
    string stray;
    if (reject_unknown(args, {"id", "track", "points"}, stray)) {
        return {"ERR SYNTAX " + stray};
    }
    IdResult ident = require_id(args, "id");
    if (!ident.ok) {
        return {ident.code};
    }
    TrackResult track = require_track(args, track_names());
    if (!track.ok) {
        return {track.code};
    }
    IntResult points = require_int(args, "points", 1, 5);
    if (!points.ok) {
        return {points.code};
    }
    Vigilante* found = registry_.get(ident.value);
    if (found == nullptr) {
        return {"ERR NOTFOUND " + ident.value};
    }
    Vigilante& vig = *found;
    i64 value = track_value(vig, track.value) + points.value;
    if (value > track_cap(track.value)) {
        return {"ERR LIMIT " + track.value};
    }
    i64 cost = upgrade_cost(track.value) * points.value;
    Campaign& camp = registry_.campaign();
    if (cost > camp.budget) {
        return {"ERR BUDGET need=" + to_string(cost) + " have=" + to_string(camp.budget)};
    }
    journal_.capture(registry_);
    set_track(vig, track.value, value);
    camp.budget -= cost;
    return {"OK UPGRADE id=" + vig.vid + " track=" + track.value + " value=" + to_string(value) +
            " cost=" + to_string(cost) + " budget=" + to_string(camp.budget)};
}

vector<string> OperationEngine::handle_rollback(const Args& args) {
    string stray;
    if (reject_unknown(args, {"steps"}, stray)) {
        return {"ERR SYNTAX " + stray};
    }
    IntResult steps = require_int(args, "steps", 1, MAX_DEPTH);
    if (!steps.ok) {
        return {steps.code};
    }
    if (!registry_.ready()) {
        return {"ERR STATE"};
    }
    ReplayResult result = journal_.replay(registry_, steps.value);
    if (result.status != Status::Ok) {
        return {result.code};
    }
    return {"OK ROLLBACK steps=" + to_string(steps.value) + " restored=" + to_string(result.turn) +
            " turn=" + to_string(result.turn)};
}

Registry& OperationEngine::registry() {
    return registry_;
}
