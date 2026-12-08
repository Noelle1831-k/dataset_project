#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::effective(const Vigilante& vig) {
    return vig.skill * 3 + vig.stealth * 2 + vig.weapon * 5;
}

string engine::status_of(const Vigilante& vig) {
    if (vig.heat >= HEAT_LOCKDOWN) {
        return "LOCKDOWN";
    }
    if (vig.heat >= HEAT_ALERT) {
        return "ALERT";
    }
    return "CLEAR";
}

string engine::alert_label(const Vigilante& vig) {
    return vig.heat >= HEAT_ALERT ? "HIGH" : "LOW";
}

void engine::add_heat(Vigilante& vig, i64 amount) {
    vig.heat = min<i64>(MAX_HEAT, vig.heat + amount);
}

void engine::add_score(Vigilante& vig, i64 amount) {
    vig.score = max<i64>(0, vig.score + amount);
}

i64 engine::track_value(const Vigilante& vig, const string& track) {
    if (track == "skill") {
        return vig.skill;
    }
    if (track == "stealth") {
        return vig.stealth;
    }
    return vig.weapon;
}

void engine::set_track(Vigilante& vig, const string& track, i64 value) {
    if (track == "skill") {
        vig.skill = value;
    } else if (track == "stealth") {
        vig.stealth = value;
    } else {
        vig.weapon = value;
    }
}

Vigilante engine::build_vigilante(const string& vid, i64 skill, i64 stealth) {
    Vigilante vig;
    vig.vid = vid;
    vig.skill = skill;
    vig.stealth = stealth;
    return vig;
}

Campaign engine::build_campaign(i64 districts, i64 budget) {
    Campaign camp;
    camp.districts = districts;
    camp.budget = budget;
    camp.turn = 0;
    camp.initialized = true;
    return camp;
}

const vector<string>& engine::track_names() {
    static const vector<string> names = {"skill", "stealth", "weapon"};
    return names;
}

i64 engine::track_cap(const string& track) {
    if (track == "skill" || track == "stealth") {
        return MAX_STAT;
    }
    return MAX_WEAPON;
}

i64 engine::upgrade_cost(const string& track) {
    if (track == "skill") {
        return 9;
    }
    if (track == "stealth") {
        return 7;
    }
    return 12;
}
