#include "common.hpp"
using namespace std;
using namespace engine;

string Engine::init(const string &first, const string &second) {
    registry.reset();
    journal.clear();
    ready = true;
    team_a = first;
    team_b = second;
    tick = 0;
    return "OK INIT a=" + first + " b=" + second + " tick=0";
}

string Engine::reg(const string &uid, const string &side, const string &role,
                   i64 hp, i64 atk, i64 defense, i64 spd) {
    if (!ready) throw InputError("STATE");
    if (!registry.add(make_unit(uid, side, role, hp, atk, defense, spd))) throw InputError("DUPLICATE");
    return "OK REGISTER id=" + uid + " side=" + side + " role=" + role + " hp=" + to_string(hp);
}

string Engine::act(const string &actor_id, const string &target_id, const string &skill) {
    if (!ready) throw InputError("STATE");
    Unit *actor = registry.get(actor_id);
    Unit *target = registry.get(target_id);
    if (actor == nullptr || target == nullptr) throw InputError("NOT_FOUND");
    if (actor->hp <= 0) throw InputError("POLICY");
    i64 damage = 0;
    i64 healed = 0;
    if (skill == "guard") {
        if (actor_id != target_id) throw InputError("TARGET");
        actor->guard = 1;
    } else if (skill == "heal") {
        if (target->hp <= 0 || target->side != actor->side) throw InputError("POLICY");
        i64 amount = max<i64>(1, actor->atk * (100 + role_bonus(*actor)) / 100 * 140 / 100);
        healed = apply_heal(*target, amount);
    } else {
        if (target->hp <= 0) throw InputError("TARGET");
        if (skill == "heavy" && actor->energy < 40) throw InputError("POLICY");
        damage = apply_damage(*target, effective_power(*actor, skill));
    }
    if (skill == "heavy") actor->energy = max<i64>(0, actor->energy - 40);
    else if (skill == "strike") actor->energy = min<i64>(100, actor->energy + 20);
    else if (skill == "guard") actor->energy = min<i64>(100, actor->energy + 30);
    else actor->energy = min<i64>(100, actor->energy + 25);
    journal.record(tick, registry);
    ++tick;
    return "OK ACT tick=" + to_string(tick) + " actor=" + actor_id + " target=" + target_id +
           " skill=" + skill + " damage=" + to_string(damage) + " heal=" + to_string(healed) +
           " hp=" + to_string(target->hp) + " status=" + unit_label(*target) + " winner=" + winner();
}

string Engine::undo() {
    if (journal.empty()) throw InputError("EMPTY");
    Snapshot frame;
    if (!journal.undo(frame)) throw InputError("EMPTY");
    tick = frame.tick;
    registry.restore(frame);
    return "OK UNDO tick=" + to_string(tick);
}

string Engine::winner() const {
    int alive_a = registry.count_side("A", true);
    int alive_b = registry.count_side("B", true);
    if (alive_a > 0 && alive_b > 0) return "NONE";
    if (alive_a > 0) return "A";
    if (alive_b > 0) return "B";
    return "DRAW";
}

string Engine::status_line() const {
    int alive_a = registry.count_side("A", true);
    int alive_b = registry.count_side("B", true);
    return "STATE tick=" + to_string(tick) + " units=" + to_string(registry.count()) +
           " activeA=" + to_string(alive_a) + " activeB=" + to_string(alive_b) +
           " winner=" + winner() + " journal=" + to_string(journal.depth());
}

vector<string> Engine::unit_lines() const {
    vector<string> lines;
    for (const Unit &unit : registry.all()) {
        lines.push_back("UNIT id=" + unit.uid + " side=" + unit.side + " role=" + unit.role +
                        " hp=" + to_string(unit.hp) + "/" + to_string(unit.max_hp) +
                        " energy=" + to_string(unit.energy) + " guard=" + to_string(unit.guard) +
                        " status=" + unit_label(unit));
    }
    return lines;
}
