#include "app.hpp"

namespace duel {

static std::string fmt_spawn(const std::string &nid, int hp, int stamina,
                             int atk, int stance) {
    std::string line = "OK SPAWN " + nid + " " + std::to_string(hp);
    line += " " + std::to_string(stamina) + " " + std::to_string(atk);
    line += " " + std::string(stance_name(stance));
    return line;
}

std::string do_spawn(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARGS";
    }
    const std::string &nid = args[0];
    if (!valid_id(nid)) {
        return "ERR ARGS";
    }
    if (find_ninja(st, nid) != NULL) {
        return "ERR DUP_ID";
    }
    int duel = 0;
    if (!parse_duel(args[1], st.duels, &duel)) {
        return "ERR NO_DUEL";
    }
    long long hp = 0;
    long long stamina = 0;
    long long atk = 0;
    if (!parse_int(args[2], &hp) || !parse_int(args[3], &stamina) ||
        !parse_int(args[4], &atk)) {
        return "ERR ARGS";
    }
    if (hp < 1 || hp > MAX_HP || stamina < 1 || stamina > MAX_STAMINA) {
        return "ERR RANGE";
    }
    if (atk < 1 || atk > MAX_ATK) {
        return "ERR RANGE";
    }
    int stance = stance_from_token(args[5]);
    if (stance < 0) {
        return "ERR STANCE";
    }
    if (count_ninjas(st) >= MAX_NINJAS) {
        return "ERR FULL";
    }
    record_snapshot(hist, st);
    Ninja n;
    n.nid = nid;
    n.duel = duel;
    n.hp = (int)hp;
    n.stamina = (int)stamina;
    n.atk = (int)atk;
    n.stance = stance;
    n.x = 4;
    n.y = 4;
    n.seq = st.seq;
    add_ninja(st, n);
    return fmt_spawn(nid, n.hp, n.stamina, n.atk, n.stance);
}

std::string do_move(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    Ninja *ninja = find_ninja(st, args[0]);
    if (ninja == NULL) {
        return "ERR NO_NINJA";
    }
    long long dx = 0;
    long long dy = 0;
    if (!parse_int(args[1], &dx) || !parse_int(args[2], &dy)) {
        return "ERR ARGS";
    }
    if (ninja->stamina < 3) {
        return "ERR STAMINA";
    }
    long long nx = (long long)ninja->x + dx;
    long long ny = (long long)ninja->y + dy;
    if (nx < 0 || nx >= GRID || ny < 0 || ny >= GRID) {
        return "ERR BOUNDS";
    }
    record_snapshot(hist, st);
    ninja->x = (int)nx;
    ninja->y = (int)ny;
    ninja->stamina -= 3;
    std::string line = "OK MOVE " + ninja->nid + " " + std::to_string(ninja->x);
    line += " " + std::to_string(ninja->y) + " " + std::to_string(ninja->stamina);
    return line;
}

std::string do_strike(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    Ninja *attacker = find_ninja(st, args[0]);
    Ninja *target = find_ninja(st, args[1]);
    if (attacker == NULL || target == NULL) {
        return "ERR NO_NINJA";
    }
    if (attacker->nid == target->nid) {
        return "ERR SELF";
    }
    if (attacker->hp <= 0 || target->hp <= 0) {
        return "ERR DOWN";
    }
    if (attacker->duel != target->duel) {
        return "ERR DUEL_MISMATCH";
    }
    long long power = 0;
    if (!parse_int(args[2], &power)) {
        return "ERR ARGS";
    }
    if (power < 1 || power > 20) {
        return "ERR RANGE";
    }
    if (attacker->stamina < power) {
        return "ERR STAMINA";
    }
    int bonus = stance_bonus(attacker->stance);
    int dist = std::abs(attacker->x - target->x);
    int other = std::abs(attacker->y - target->y);
    if (other > dist) {
        dist = other;
    }
    int dmg = (int)(power * attacker->atk / 10) + bonus;
    if (dist <= 1) {
        dmg = dmg * 2;
    }
    record_snapshot(hist, st);
    int applied = dmg;
    if (applied > target->hp) {
        applied = target->hp;
    }
    target->hp -= applied;
    attacker->stamina -= (int)power;
    target->stamina += 1;
    if (target->stamina > MAX_STAMINA) {
        target->stamina = MAX_STAMINA;
    }
    st.strikes += 1;
    st.dmg_sum += applied;
    std::string line = "OK STRIKE " + attacker->nid + " " + target->nid;
    line += " " + std::to_string(applied) + " " + std::to_string(target->hp);
    return line;
}

std::string do_reset(Store &st, History &hist) {
    record_snapshot(hist, st);
    st.ninjas.clear();
    return "OK RESET";
}

}
