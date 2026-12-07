#include "app.hpp"

using namespace std;

static void record(History &hist, Store &st) {
    hist.push(st.snapshot());
}

vector<string> doInit(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() != 3) {
        return vector<string>{err("ARGS")};
    }
    WordResult mode = parseMode(toks[1]);
    if (!mode.ok) {
        return vector<string>{err("MODE")};
    }
    ParseResult budget = parseInteger(toks[2], 1, 10000);
    if (!budget.ok) {
        return vector<string>{err("RANGE")};
    }
    record(hist, st);
    st.reset();
    st.mode = mode.value;
    st.budget = budget.value;
    return vector<string>{"OK INIT " + mode.value + " " + to_string(budget.value)};
}

vector<string> doAdd(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() != 7) {
        return vector<string>{err("ARGS")};
    }
    ParseResult fid = parseId(toks[1]);
    if (!fid.ok) {
        return vector<string>{err("RANGE")};
    }
    WordResult team = parseTeam(toks[2]);
    if (!team.ok) {
        return vector<string>{err("TEAM")};
    }
    ParseResult hp = parseInteger(toks[3], 1, MAX_HP);
    ParseResult atk = parseInteger(toks[4], 0, 999);
    ParseResult armor = parseInteger(toks[5], 0, 999);
    ParseResult speed = parseInteger(toks[6], 1, 999);
    if (!hp.ok || !atk.ok || !armor.ok || !speed.ok) {
        return vector<string>{err("RANGE")};
    }
    if (st.find(fid.value) != nullptr) {
        return vector<string>{err("DUP_ID")};
    }
    if ((int)st.fighters.size() >= CAPACITY) {
        return vector<string>{err("CAPACITY")};
    }
    record(hist, st);
    st.append(makeFighter(fid.value, team.value, hp.value, atk.value, armor.value, speed.value));
    return vector<string>{"OK ADD " + to_string(fid.value)};
}

static vector<string> actGuard(Store &st, History &hist, Fighter &unit) {
    if (unit.hp <= 0) {
        return vector<string>{err("DEAD")};
    }
    if (unit.guards != 0) {
        return vector<string>{err("ACTION")};
    }
    record(hist, st);
    unit.guards = 1;
    unit.score += 5;
    return vector<string>{"OK GUARD " + to_string(unit.id)};
}

static vector<string> actMove(Store &st, History &hist, Fighter &unit, int zone) {
    if (unit.hp <= 0) {
        return vector<string>{err("DEAD")};
    }
    record(hist, st);
    if (unit.zone != zone) {
        unit.zone = zone;
        unit.score += 20;
    }
    return vector<string>{"MOVE " + to_string(unit.id) + " " + to_string(zone)};
}

static vector<string> actStrike(Store &st, History &hist, Fighter &unit, const string &targetText) {
    if (unit.hp <= 0) {
        return vector<string>{err("DEAD")};
    }
    ParseResult tid = parseId(targetText);
    if (!tid.ok) {
        return vector<string>{err("RANGE")};
    }
    if (tid.value == unit.id) {
        return vector<string>{err("TARGET")};
    }
    Fighter *target = st.find(tid.value);
    if (target == nullptr || target->hp <= 0) {
        return vector<string>{err("TARGET")};
    }
    record(hist, st);
    int damage = unit.atk + unit.speed / 4 - target->armor;
    if (damage < 1) {
        damage = 1;
    }
    if (target->guards != 0) {
        damage = damage / 2;
        if (damage < 1) {
            damage = 1;
        }
        target->guards = 0;
    }
    target->hp -= damage;
    if (target->hp < 0) {
        target->hp = 0;
    }
    st.totalDmg += damage;
    unit.score += damage;
    if (target->hp == 0) {
        unit.score += 100;
        unit.elims += 1;
    }
    return vector<string>{"HIT " + to_string(unit.id) + " " + to_string(target->id) + " "
        + to_string(damage) + " " + to_string(target->hp)};
}

vector<string> doAct(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() < 3) {
        return vector<string>{err("ARGS")};
    }
    ParseResult fid = parseId(toks[1]);
    if (!fid.ok) {
        return vector<string>{err("RANGE")};
    }
    Fighter *unit = st.find(fid.value);
    if (unit == nullptr) {
        return vector<string>{err("NO_ID")};
    }
    string action = upperWord(toks[2]);
    if (action == "GUARD") {
        if (toks.size() != 3) {
            return vector<string>{err("ARGS")};
        }
        return actGuard(st, hist, *unit);
    }
    if (action == "MOVE") {
        if (toks.size() != 4) {
            return vector<string>{err("ARGS")};
        }
        ParseResult zone = parseInteger(toks[3], 1, FLAG_ZONE);
        if (!zone.ok) {
            return vector<string>{err("RANGE")};
        }
        return actMove(st, hist, *unit, zone.value);
    }
    if (action == "STRIKE") {
        if (toks.size() != 4) {
            return vector<string>{err("ARGS")};
        }
        return actStrike(st, hist, *unit, toks[3]);
    }
    return vector<string>{err("ACTION")};
}

vector<string> doTick(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() > 2) {
        return vector<string>{err("ARGS")};
    }
    int count = 1;
    if (toks.size() == 2) {
        ParseResult parsed = parseInteger(toks[1], 1, 1000);
        if (!parsed.ok) {
            return vector<string>{err("RANGE")};
        }
        count = parsed.value;
    }
    if (st.tick + count > st.budget) {
        return vector<string>{err("BUDGET")};
    }
    record(hist, st);
    vector<string> lines;
    for (int step = 0; step < count; step += 1) {
        st.tick += 1;
        for (size_t i = 0; i < st.fighters.size(); i += 1) {
            Fighter &unit = st.fighters[i];
            unit.guards = 0;
            if (unit.hp > 0 && unit.hp < unit.maxhp && st.tick % 3 == 0) {
                unit.hp += 1;
            }
        }
        st.flag = 0;
        if (st.mode == "CTF") {
            vector<Fighter *> holders;
            for (size_t i = 0; i < st.fighters.size(); i += 1) {
                if (st.fighters[i].hp > 0 && st.fighters[i].zone == FLAG_ZONE) {
                    holders.push_back(&st.fighters[i]);
                }
            }
            if (holders.size() == 1) {
                string team = holders[0]->team;
                st.flag = holders[0]->id;
                if (team == "RED") {
                    st.redCaps += 1;
                } else {
                    st.blueCaps += 1;
                }
                for (size_t i = 0; i < st.fighters.size(); i += 1) {
                    if (st.fighters[i].hp > 0 && st.fighters[i].team == team) {
                        st.fighters[i].score += 50;
                    }
                }
            }
        }
        string flagText = st.flag > 0 ? to_string(st.flag) : "-";
        lines.push_back("TICK " + to_string(st.tick) + " " + to_string(st.aliveCount("RED")) + " "
            + to_string(st.aliveCount("BLUE")) + " " + flagText);
    }
    return lines;
}
