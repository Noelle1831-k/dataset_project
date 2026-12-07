#include "app.hpp"
using namespace std;

string recruit(Game &game, int tid, int units) {
    if (!valid_tid(game, tid)) {
        return error_line("BAD_TERRITORY");
    }
    if (units <= 0 || units > 100000) {
        return error_line("BAD_UNITS");
    }
    Territory &territory = game.terr[tid - 1];
    if (territory.owner != 1) {
        return error_line("NOT_OWNED");
    }
    int cost = units * RECRUIT_COST;
    if (cost > game.gold) {
        return error_line("INSUFFICIENT_GOLD");
    }
    record(game, "RECRUIT");
    game.gold -= cost;
    territory.garrison += units;
    return ok_line("RECRUIT " + to_string(tid) + " " + to_string(units) + " gold=" + to_string(game.gold));
}

string develop(Game &game, int tid) {
    if (!valid_tid(game, tid)) {
        return error_line("BAD_TERRITORY");
    }
    Territory &territory = game.terr[tid - 1];
    if (territory.owner != 1) {
        return error_line("NOT_OWNED");
    }
    if (territory.level >= MAX_LEVEL) {
        return error_line("MAX_LEVEL");
    }
    int cost = (territory.level + 1) * DEVELOP_BASE;
    if (cost > game.gold) {
        return error_line("INSUFFICIENT_GOLD");
    }
    record(game, "DEVELOP");
    game.gold -= cost;
    territory.level += 1;
    territory.value += 10;
    return ok_line("DEVELOP " + to_string(tid) + " level=" + to_string(territory.level) + " gold=" + to_string(game.gold));
}

string move_army(Game &game, int src, int dst, int units) {
    if (!valid_tid(game, src) || !valid_tid(game, dst)) {
        return error_line("BAD_TERRITORY");
    }
    if (units <= 0 || units > 100000) {
        return error_line("BAD_UNITS");
    }
    Territory &source = game.terr[src - 1];
    Territory &target = game.terr[dst - 1];
    if (source.owner != 1 || target.owner != 1) {
        return error_line("NOT_OWNED");
    }
    if (!adjacent(game, src, dst)) {
        return error_line("NOT_ADJACENT");
    }
    if (source.garrison < units) {
        return error_line("INSUFFICIENT_UNITS");
    }
    record(game, "MOVE");
    source.garrison -= units;
    target.garrison += units;
    return ok_line("MOVE " + to_string(src) + " " + to_string(dst) + " " + to_string(units));
}

string attack(Game &game, int src, int dst, int units) {
    if (!valid_tid(game, src) || !valid_tid(game, dst)) {
        return error_line("BAD_TERRITORY");
    }
    if (units <= 0 || units > 100000) {
        return error_line("BAD_UNITS");
    }
    Territory &source = game.terr[src - 1];
    Territory &target = game.terr[dst - 1];
    if (source.owner != 1) {
        return error_line("NOT_OWNED");
    }
    if (!adjacent(game, src, dst)) {
        return error_line("NOT_ADJACENT");
    }
    if (target.owner == 1) {
        return error_line("ALREADY_OWNED");
    }
    if (source.garrison < units) {
        return error_line("INSUFFICIENT_UNITS");
    }
    record(game, "ATTACK");
    source.garrison -= units;
    int defence = target.garrison * DEFENCE_POWER + FORTIFICATION;
    if (units * ATTACK_POWER >= defence) {
        int survivors = units - (defence + ATTACK_POWER - 1) / ATTACK_POWER;
        if (survivors < 0) {
            survivors = 0;
        }
        target.owner = 1;
        target.garrison = survivors;
        return ok_line("ATTACK " + to_string(dst) + " CAPTURED garrison=" + to_string(survivors) + " gold=" + to_string(game.gold));
    }
    int dealt = (units * ATTACK_POWER) / DEFENCE_POWER;
    int remaining = target.garrison - dealt;
    if (remaining < 0) {
        remaining = 0;
    }
    target.garrison = remaining;
    return ok_line("ATTACK " + to_string(dst) + " REPELLED lost=" + to_string(units) + " enemy=" + to_string(remaining));
}

string step(Game &game) {
    int income = income_of(game);
    record(game, "STEP");
    game.gold += income;
    for (size_t index = 0; index < game.terr.size(); index += 1) {
        if (game.terr[index].owner == 0) {
            game.terr[index].garrison += NEUTRAL_GROWTH;
        }
    }
    game.turn += 1;
    return ok_line("STEP turn=" + to_string(game.turn) + " gold=" + to_string(game.gold) + " income=" + to_string(income));
}
