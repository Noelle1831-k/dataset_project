#include "app.hpp"

namespace {
int resolveAttack(World &world, Survivor &s) {
    int threat = world.threat[static_cast<std::size_t>(s.zone)];
    int power = s.atk + s.supply / 10 + (world.tick % 3);
    if (power >= threat) {
        s.score += threat * 8 + 20;
        s.supply += 4;
        world.threat[static_cast<std::size_t>(s.zone)] = threat / 2;
    } else {
        s.takeDamage(threat - power);
        s.score += 4;
        world.threat[static_cast<std::size_t>(s.zone)] = threat + 2;
    }
    return world.threat[static_cast<std::size_t>(s.zone)];
}
}

std::string cmdInit(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 4);
    std::string sid = parseId(tokens[1]);
    std::string kind = upperToken(tokens[2]);
    int stats[4] = {0, 0, 0, 0};
    if (!lookupChar(kind, stats)) {
        throw AppError{"CHAR"};
    }
    int zone = parseZone(tokens[3]);
    Survivor *s = world.create(sid, kind, zone);
    return "OK " + s->sid + " " + std::to_string(s->zone) + " " +
        std::to_string(s->hp) + " " + std::to_string(s->stam);
}

std::string cmdMove(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 3);
    std::string sid = parseId(tokens[1]);
    int zone = parseZone(tokens[2]);
    Survivor *s = world.find(sid);
    if (!s->alive) {
        throw AppError{"DEAD"};
    }
    int dz = zone > s->zone ? zone - s->zone : s->zone - zone;
    if (dz > 3) {
        throw AppError{"RANGE"};
    }
    int cost = 0;
    if (dz == 0) {
        cost = 2;
    } else if (s->charName == "RUNNER") {
        cost = dz * 3 + 5;
    } else {
        cost = dz * 4 + 8;
    }
    if (s->stam < cost) {
        throw AppError{"STAM"};
    }
    s->stam -= cost;
    s->zone = zone;
    int found = (zone * 7 + world.tick * 3) % 9 + 1;
    s->supply += found;
    int threat = world.threat[static_cast<std::size_t>(zone)];
    if (threat > s->deff + 3) {
        s->takeDamage((threat - s->deff) / 3);
    }
    return "MOVE " + s->sid + " " + std::to_string(s->zone) + " " +
        std::to_string(s->stam) + " " + std::to_string(s->hp) + " " +
        std::to_string(s->supply);
}

std::string cmdAct(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 3);
    std::string sid = parseId(tokens[1]);
    std::string action = parseAction(tokens[2]);
    Survivor *s = world.find(sid);
    if (!s->alive) {
        throw AppError{"DEAD"};
    }
    if (action == "ATTACK") {
        s->spend(10);
        resolveAttack(world, *s);
    } else if (action == "EVADE") {
        s->spend(12);
        int *slot = &world.threat[static_cast<std::size_t>(s->zone)];
        *slot = *slot / 2;
        s->score += 3;
        if (s->charName == "RUNNER") {
            s->score += 2;
        }
    } else if (action == "SCAVENGE") {
        s->spend(6);
        int gain = (s->zone * 11 + world.tick * 7) % 13 + 2;
        if (s->charName == "SCOUT") {
            gain = gain * 2;
        }
        s->supply += gain;
        s->score += 1;
    } else if (action == "REST") {
        s->regen(15);
        if (s->supply > 0) {
            s->supply -= 1;
            s->heal(2);
        }
    }
    return "ACT " + s->sid + " " + action + " " + std::to_string(s->score) +
        " " + std::to_string(s->hp) + " " + std::to_string(s->supply) + " " +
        std::to_string(world.threat[static_cast<std::size_t>(s->zone)]);
}

std::string cmdStep(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 1);
    world.tick += 1;
    for (std::size_t i = 0; i < world.survivors.size(); ++i) {
        Survivor &s = world.survivors[i];
        if (!s.alive) {
            continue;
        }
        s.regen(6);
        int *slot = &world.threat[static_cast<std::size_t>(s.zone)];
        *slot += (world.tick % 4) + 1;
        if (*slot > s.deff) {
            s.takeDamage((*slot - s.deff) / 4);
        }
        if (s.supply > 0) {
            s.supply -= s.supply / 20;
        }
    }
    return "TICK " + std::to_string(world.tick) + " " +
        std::to_string(world.aliveCount()) + " " + std::to_string(scoreTotal(world));
}

std::string cmdExtract(World &world, const std::vector<std::string> &tokens) {
    requireTokens(tokens, 2);
    std::string sid = parseId(tokens[1]);
    Survivor *s = world.find(sid);
    if (!s->alive) {
        throw AppError{"DEAD"};
    }
    int banked = s->score;
    world.remove(sid);
    world.escaped += banked;
    return "EXTRACT " + sid + " " + std::to_string(banked) + " " +
        std::to_string(world.escaped);
}
