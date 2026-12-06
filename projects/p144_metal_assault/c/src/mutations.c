#include "app.h"

char *cmd_spawn(World *w, const Tokens *tokens) {
    int eid = 0;
    int hp = 0;
    int threat = 0;
    int armor = 0;
    if (!has_args(tokens, 4)) {
        return err_msg("ARGS");
    }
    if (!arg_int(tokens, 1, &eid) || !arg_int(tokens, 2, &hp)) {
        return err_msg("ARGS");
    }
    if (!arg_int(tokens, 3, &threat) || !arg_int(tokens, 4, &armor)) {
        return err_msg("ARGS");
    }
    if (!in_range(eid, 1, 999) || !in_range(hp, 1, 500)) {
        return err_msg("RANGE");
    }
    if (!in_range(threat, 1, 100) || !in_range(armor, 0, 50)) {
        return err_msg("RANGE");
    }
    if (find_enemy(w, eid) != NULL) {
        return err_msg("DUP_ID");
    }
    if (w->enemy_count >= MAX_ENEMIES) {
        return err_msg("RANGE");
    }
    Enemy *e = &w->enemies[w->enemy_count];
    e->id = eid;
    e->hp = hp;
    e->maxhp = hp;
    e->threat = threat;
    e->armor = armor;
    e->alive = 1;
    w->enemy_count += 1;
    return make_msg("OK SPAWN enemy=%d hp=%d threat=%d armor=%d", eid, hp, threat, armor);
}

char *cmd_engage(World *w, const Tokens *tokens) {
    int sid = 0;
    int eid = 0;
    int shots = 0;
    if (!has_args(tokens, 3)) {
        return err_msg("ARGS");
    }
    if (!arg_int(tokens, 1, &sid) || !arg_int(tokens, 2, &eid)) {
        return err_msg("ARGS");
    }
    if (!arg_int(tokens, 3, &shots)) {
        return err_msg("ARGS");
    }
    if (!in_range(shots, 1, AMMO_MAX)) {
        return err_msg("RANGE");
    }
    Soldier *soldier = find_soldier(w, sid);
    if (soldier == NULL) {
        return err_msg("NOT_FOUND");
    }
    Enemy *enemy = find_enemy(w, eid);
    if (enemy == NULL) {
        return err_msg("NOT_FOUND");
    }
    if (!enemy->alive) {
        return err_msg("DEAD");
    }
    if (shots > soldier->ammo) {
        return err_msg("AMMO");
    }
    int used = 0;
    int total = 0;
    int killed = 0;
    while (used < shots) {
        if (enemy->hp <= 0) {
            break;
        }
        soldier->ammo -= 1;
        soldier->shots += 1;
        used += 1;
        int raw = soldier->tier * 10 - enemy->armor;
        int applied = raw > 0 ? raw : 1;
        if (applied > enemy->hp) {
            applied = enemy->hp;
        }
        enemy->hp -= applied;
        total += applied;
        soldier->score += applied;
        if (enemy->hp == 0) {
            enemy->alive = 0;
            soldier->kills += 1;
            soldier->score += enemy->threat * 10;
            killed = 1;
            break;
        }
    }
    const char *status = killed ? "KILLED" : "ACTIVE";
    return make_msg("OK ENGAGE soldier=%d enemy=%d shots=%d damage=%d enemy_hp=%d %s ammo=%d score=%d",
                    sid, eid, used, total, enemy->hp, status, soldier->ammo, soldier->score);
}

char *cmd_reload(World *w, const Tokens *tokens) {
    int sid = 0;
    int rounds = 0;
    if (!has_args(tokens, 2)) {
        return err_msg("ARGS");
    }
    if (!arg_int(tokens, 1, &sid) || !arg_int(tokens, 2, &rounds)) {
        return err_msg("ARGS");
    }
    if (!in_range(rounds, 1, AMMO_MAX)) {
        return err_msg("RANGE");
    }
    Soldier *soldier = find_soldier(w, sid);
    if (soldier == NULL) {
        return err_msg("NOT_FOUND");
    }
    if (soldier->ammo + rounds > AMMO_MAX) {
        return err_msg("AMMO_CAP");
    }
    int cost = rounds * 3;
    if (w->funds < cost) {
        return err_msg("FUNDS");
    }
    w->funds -= cost;
    soldier->ammo += rounds;
    return make_msg("OK RELOAD soldier=%d ammo=%d funds=%d", sid, soldier->ammo, w->funds);
}

char *cmd_upgrade(World *w, const Tokens *tokens) {
    int sid = 0;
    if (!has_args(tokens, 1)) {
        return err_msg("ARGS");
    }
    if (!arg_int(tokens, 1, &sid)) {
        return err_msg("ARGS");
    }
    Soldier *soldier = find_soldier(w, sid);
    if (soldier == NULL) {
        return err_msg("NOT_FOUND");
    }
    if (soldier->tier >= MAX_TIER) {
        return err_msg("MAX_TIER");
    }
    int cost = 40 * soldier->tier;
    if (w->funds < cost) {
        return err_msg("FUNDS");
    }
    w->funds -= cost;
    soldier->tier += 1;
    return make_msg("OK UPGRADE soldier=%d tier=%d funds=%d", sid, soldier->tier, w->funds);
}
