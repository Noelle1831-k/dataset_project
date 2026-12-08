#include "common.hpp"

namespace engine {

string team_name(Team team) {
    if (team == Team::Alpha) {
        return "ALPHA";
    }
    if (team == Team::Beta) {
        return "BETA";
    }
    return "NONE";
}

string weapon_name(Weapon weapon) {
    switch (weapon) {
        case Weapon::Rifle: return "RIFLE";
        case Weapon::Smg: return "SMG";
        case Weapon::Sniper: return "SNIPER";
        case Weapon::Shotgun: return "SHOTGUN";
        default: return "-";
    }
}

string tactic_name(Tactic tactic) {
    switch (tactic) {
        case Tactic::Assault: return "ASSAULT";
        case Tactic::Cover: return "COVER";
        case Tactic::Flank: return "FLANK";
        default: return "-";
    }
}

string unit_status_name(UnitStatus status) {
    return status == UnitStatus::Active ? "ACTIVE" : "DOWN";
}

bool team_from_text(const string &text, Team &team) {
    if (text == "ALPHA") {
        team = Team::Alpha;
    } else if (text == "BETA") {
        team = Team::Beta;
    } else {
        return false;
    }
    return true;
}

bool weapon_from_text(const string &text, Weapon &weapon) {
    if (text == "RIFLE") {
        weapon = Weapon::Rifle;
    } else if (text == "SMG") {
        weapon = Weapon::Smg;
    } else if (text == "SNIPER") {
        weapon = Weapon::Sniper;
    } else if (text == "SHOTGUN") {
        weapon = Weapon::Shotgun;
    } else {
        return false;
    }
    return true;
}

bool tactic_from_text(const string &text, Tactic &tactic) {
    if (text == "ASSAULT") {
        tactic = Tactic::Assault;
    } else if (text == "COVER") {
        tactic = Tactic::Cover;
    } else if (text == "FLANK") {
        tactic = Tactic::Flank;
    } else {
        return false;
    }
    return true;
}

bool status_from_text(const string &text, UnitStatus &status) {
    if (text == "ACTIVE") {
        status = UnitStatus::Active;
    } else if (text == "DOWN") {
        status = UnitStatus::Down;
    } else {
        return false;
    }
    return true;
}

i64 weapon_base(Weapon weapon) {
    switch (weapon) {
        case Weapon::Rifle: return 240;
        case Weapon::Smg: return 180;
        case Weapon::Sniper: return 320;
        case Weapon::Shotgun: return 280;
        default: return 0;
    }
}

i64 weapon_rate(Weapon weapon) {
    switch (weapon) {
        case Weapon::Rifle: return 15;
        case Weapon::Smg: return 18;
        case Weapon::Sniper: return 10;
        case Weapon::Shotgun: return 13;
        default: return 0;
    }
}

i64 tactic_bps(Tactic tactic) {
    switch (tactic) {
        case Tactic::Assault: return 10000;
        case Tactic::Cover: return 7500;
        case Tactic::Flank: return 11500;
        default: return 10000;
    }
}

Unit domain_create_unit(const string &callsign, Team team, Weapon weapon,
                        i64 hp, i64 armor) {
    Unit unit;
    unit.callsign = callsign;
    unit.team = team;
    unit.weapon = weapon;
    unit.hp = hp;
    unit.max_hp = hp;
    unit.armor = armor;
    unit.damage = 0;
    unit.kills = 0;
    unit.status = UnitStatus::Active;
    unit.last_zone = "-";
    return unit;
}

i64 unit_score(const Unit &unit) {
    i64 bonus = unit.status == UnitStatus::Active ? 100 : 0;
    return unit.damage + unit.kills * 100 + bonus;
}

Zone zone_initial() {
    Zone zone;
    zone.pressure = 0;
    zone.holder = "NONE";
    return zone;
}

string zone_holder(i64 pressure) {
    if (pressure >= 60) {
        return "ALPHA";
    }
    if (pressure <= -60) {
        return "BETA";
    }
    return "NONE";
}

}  // namespace engine
