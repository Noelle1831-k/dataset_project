#include "app.hpp"

namespace mutations {

static const std::vector<std::string> RIFLES = {"M24", "AWM", "SR25"};
static const std::vector<std::string> APPROACHES = {"STEALTH", "ASSAULT"};

std::vector<std::string> cmdInit(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (toks.size() != 4) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!parser::isMission(toks[1])) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    int diff = 0;
    int limit = 0;
    bool okDiff = parser::parseRange(toks[2], 1, 5, diff);
    bool okLimit = parser::parseRange(toks[3], 1, 10000, limit);
    if (!okDiff || !okLimit) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    state = store::newState();
    state.mission = toks[1];
    state.difficulty = diff;
    state.tickLimit = limit;
    state.status = "ACTIVE";
    out.push_back("OK INIT " + toks[1] + " " + std::to_string(diff) + " " + std::to_string(limit));
    return out;
}

std::vector<std::string> cmdRecruit(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (state.status == "IDLE") {
        out.push_back("ERR STATE");
        return out;
    }
    if (toks.size() != 6) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!parser::isIdent(toks[1]) || !parser::inSet(toks[3], RIFLES)) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    int skill = 0;
    int px = 0;
    int py = 0;
    bool okSkill = parser::parseRange(toks[2], 1, 100, skill);
    bool okX = parser::parseRange(toks[4], 0, 999, px);
    bool okY = parser::parseRange(toks[5], 0, 999, py);
    if (!okSkill || !okX || !okY) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    if (store::findSniper(state, toks[1]) != NULL) {
        out.push_back("ERR DUP");
        return out;
    }
    Sniper rec = store::makeSniper(toks[1], skill, toks[3], px, py);
    if (!store::addSniper(state, rec)) {
        out.push_back("ERR LIMIT");
        return out;
    }
    out.push_back("OK RECRUIT " + toks[1] + " " + toks[3]);
    return out;
}

std::vector<std::string> cmdTarget(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (state.status == "IDLE") {
        out.push_back("ERR STATE");
        return out;
    }
    if (toks.size() != 6) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!parser::isIdent(toks[1])) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    int px = 0;
    int py = 0;
    int value = 0;
    int armor = 0;
    bool okX = parser::parseRange(toks[2], 0, 999, px);
    bool okY = parser::parseRange(toks[3], 0, 999, py);
    bool okV = parser::parseRange(toks[4], 1, 10000, value);
    bool okA = parser::parseRange(toks[5], 0, 100, armor);
    if (!okX || !okY || !okV || !okA) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    if (store::findTarget(state, toks[1]) != NULL) {
        out.push_back("ERR DUP");
        return out;
    }
    Target rec = store::makeTarget(toks[1], px, py, value, armor);
    if (!store::addTarget(state, rec)) {
        out.push_back("ERR LIMIT");
        return out;
    }
    out.push_back("OK TARGET " + toks[1]);
    return out;
}

int distanceBetween(const Sniper &sniper, const Target &target) {
    int dx = sniper.x - target.x;
    if (dx < 0) {
        dx = -dx;
    }
    int dy = sniper.y - target.y;
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

int computePrep(const Sniper &sniper, const Target &target, const std::string &approach) {
    int prep = store::riflePrep(sniper.rifle);
    if (approach == "STEALTH") {
        prep += 1;
    }
    prep += distanceBetween(sniper, target) / 200;
    if (prep > 9) {
        prep = 9;
    }
    return prep;
}

std::vector<std::string> cmdPlan(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (state.status != "ACTIVE") {
        out.push_back("ERR STATE");
        return out;
    }
    if (toks.size() != 4) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!parser::inSet(toks[3], APPROACHES)) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    Sniper *sniper = store::findSniper(state, toks[1]);
    Target *target = store::findTarget(state, toks[2]);
    if (sniper == NULL || target == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    if (target->state != "ACTIVE" || sniper->status != "READY") {
        out.push_back("ERR STATE");
        return out;
    }
    if (sniper->ammo <= 0) {
        out.push_back("ERR NO_AMMO");
        return out;
    }
    int prep = computePrep(*sniper, *target, toks[3]);
    sniper->planned = true;
    sniper->target = target->id;
    sniper->approach = toks[3];
    sniper->prep = prep;
    sniper->prep0 = prep;
    out.push_back("OK PLAN " + sniper->id + " " + target->id + " " + std::to_string(prep));
    return out;
}

void clearPlans(State &state) {
    for (std::size_t i = 0; i < state.snipers.size(); i += 1) {
        Sniper &s = state.snipers[i];
        s.planned = false;
        s.target = "";
        s.approach = "";
        s.prep = 0;
        s.prep0 = 0;
    }
}

void checkMission(State &state, std::vector<std::string> &out) {
    if (state.status != "ACTIVE") {
        return;
    }
    if (store::countTargets(state, "ACTIVE") == 0) {
        state.status = "CLEARED";
        clearPlans(state);
        out.push_back("STATUS CLEARED");
        return;
    }
    if (state.tick >= state.tickLimit) {
        state.status = "TIMEOUT";
        clearPlans(state);
        for (std::size_t i = 0; i < state.targets.size(); i += 1) {
            if (state.targets[i].state == "ACTIVE") {
                state.targets[i].state = "ESCAPED";
            }
        }
        out.push_back("STATUS TIMEOUT");
    }
}

static void failMission(State &state, std::vector<std::string> &out) {
    state.status = "FAILED";
    clearPlans(state);
    for (std::size_t i = 0; i < state.targets.size(); i += 1) {
        if (state.targets[i].state == "ACTIVE") {
            state.targets[i].state = "ESCAPED";
        }
    }
    out.push_back("STATUS FAILED");
}

void resolveShot(State &state, Sniper &sniper, std::vector<std::string> &out) {
    Target *target = store::findTarget(state, sniper.target);
    if (target == NULL || target->state != "ACTIVE") {
        sniper.planned = false;
        return;
    }
    int dist = distanceBetween(sniper, *target);
    int bonus = sniper.approach == "STEALTH" ? 12 : -8;
    int acc = sniper.skill * 3 + store::rifleAcc(sniper.rifle) + bonus;
    acc = acc - dist / 40 - target->armor;
    int need = 120 + state.difficulty * 8;
    sniper.ammo -= 1;
    if (acc >= need) {
        int points = target->value;
        if (sniper.approach == "STEALTH") {
            points += target->value / 4;
        }
        if (sniper.prep0 <= 2) {
            points += 50;
        }
        sniper.kills += 1;
        sniper.score += points;
        target->state = "ELIMINATED";
        sniper.planned = false;
        out.push_back("SHOT " + sniper.id + " " + target->id + " HIT " + std::to_string(points));
        return;
    }
    sniper.misses += 1;
    sniper.planned = false;
    out.push_back("SHOT " + sniper.id + " " + target->id + " MISS " +
                  std::to_string(acc) + " " + std::to_string(need));
    int gain = sniper.approach == "ASSAULT" ? 3 : 1;
    state.alert += gain;
    out.push_back("ALERT " + std::to_string(state.alert));
    if (state.alert >= ALERT_LIMIT) {
        failMission(state, out);
    }
}

std::vector<std::string> cmdStep(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (state.status == "IDLE") {
        out.push_back("ERR STATE");
        return out;
    }
    if (toks.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int count = 0;
    if (!parser::parseRange(toks[1], 1, 100, count)) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    if (state.status != "ACTIVE") {
        out.push_back("ERR STATE");
        return out;
    }
    for (int i = 0; i < count; i += 1) {
        if (state.status != "ACTIVE") {
            break;
        }
        state.tick += 1;
        for (std::size_t j = 0; j < state.snipers.size(); j += 1) {
            Sniper &s = state.snipers[j];
            if (!s.planned || s.status != "READY") {
                continue;
            }
            s.prep -= 1;
            if (s.prep > 0) {
                continue;
            }
            resolveShot(state, s, out);
        }
        checkMission(state, out);
    }
    out.push_back("OK STEP " + std::to_string(count) + " tick " + std::to_string(state.tick));
    return out;
}

}
