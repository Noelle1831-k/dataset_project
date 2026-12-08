#include "common.h"

#define MAX_ONE_ARG 1
#define MAX_TWO_ARGS 2

static bool push_frame(Registry *registry, Journal *journal, Result *result) {
    Snapshot snapshot;
    reg_snapshot(registry, &snapshot);
    if (!jrn_push(journal, &snapshot)) {
        res_error(result, "JOURNAL_ERROR");
        return false;
    }
    return true;
}

void ops_init(Registry *registry, Journal *journal, const ArgList *args,
              Result *result) {
    const char *error = NULL;
    if (!lex_check_keys(args, NULL, 0, NULL, 0, &error)) {
        res_error(result, error);
        return;
    }
    reg_init(registry);
    jrn_clear(journal);
    res_ok(result, "OK INIT");
}

void ops_register(Registry *registry, Journal *journal, const ArgList *args,
                  Result *result) {
    static const char *const required[] = {"id", "role"};
    const char *error = NULL;
    if (!lex_check_keys(args, required, MAX_TWO_ARGS, required, MAX_TWO_ARGS,
                        &error)) {
        res_error(result, error);
        return;
    }
    const char *pid = lex_get(args, "id");
    if (!lex_valid_id(pid)) {
        res_error(result, "BAD_ID");
        return;
    }
    char role[12];
    lex_upper_copy(lex_get(args, "role"), role, sizeof(role));
    Player player;
    if (!dom_build_player(pid, role, &player, &error)) {
        res_error(result, error);
        return;
    }
    if (reg_find(registry, pid) != NULL) {
        res_error(result, "DUP_ID");
        return;
    }
    if (!push_frame(registry, journal, result)) {
        return;
    }
    if (reg_add(registry, &player) != 0) {
        res_error(result, "DUP_ID");
        return;
    }
    char line[MAX_TEXT];
    snprintf(line, sizeof(line),
             "OK REGISTER id=%s role=%s hp=%" PRId64 " atk=%" PRId64
             " def=%" PRId64, pid, role, player.hp, player.atk,
             player.defense);
    res_ok(result, line);
}

void ops_equip(Registry *registry, Journal *journal, const ArgList *args,
               Result *result) {
    static const char *const required[] = {"id", "item"};
    const char *error = NULL;
    if (!lex_check_keys(args, required, MAX_TWO_ARGS, required, MAX_TWO_ARGS,
                        &error)) {
        res_error(result, error);
        return;
    }
    const char *pid = lex_get(args, "id");
    if (!lex_valid_id(pid)) {
        res_error(result, "BAD_ID");
        return;
    }
    Player *player = reg_find(registry, pid);
    if (player == NULL) {
        res_error(result, "NO_PLAYER");
        return;
    }
    char item[8];
    lex_upper_copy(lex_get(args, "item"), item, sizeof(item));
    if (!dom_gear_exists(item)) {
        res_error(result, "UNKNOWN_ITEM");
        return;
    }
    if (!push_frame(registry, journal, result)) {
        return;
    }
    if (!dom_apply_gear(player, item, &error)) {
        res_error(result, error);
        return;
    }
    char line[MAX_TEXT];
    snprintf(line, sizeof(line),
             "OK EQUIP id=%s item=%s atk=%" PRId64 " def=%" PRId64
             " hp=%" PRId64 " max=%" PRId64, pid, item, player->atk,
             player->defense, player->hp, player->max_hp);
    res_ok(result, line);
}

void ops_strike(Registry *registry, Journal *journal, const ArgList *args,
                Result *result) {
    static const char *const required[] = {"attacker", "target"};
    const char *error = NULL;
    if (!lex_check_keys(args, required, MAX_TWO_ARGS, required, MAX_TWO_ARGS,
                        &error)) {
        res_error(result, error);
        return;
    }
    const char *attacker_id = lex_get(args, "attacker");
    const char *target_id = lex_get(args, "target");
    if (!lex_valid_id(attacker_id) || !lex_valid_id(target_id)) {
        res_error(result, "BAD_ID");
        return;
    }
    if (strcmp(attacker_id, target_id) == 0) {
        res_error(result, "SELF_TARGET");
        return;
    }
    Player *attacker = reg_find(registry, attacker_id);
    if (attacker == NULL) {
        res_error(result, "NO_ACTOR");
        return;
    }
    Player *target = reg_find(registry, target_id);
    if (target == NULL) {
        res_error(result, "NO_TARGET");
        return;
    }
    if (!dom_alive(attacker) || !dom_alive(target)) {
        res_error(result, "KO");
        return;
    }
    if (!push_frame(registry, journal, result)) {
        return;
    }
    int64_t damage = dom_strike_damage(attacker, target);
    target->hp -= damage;
    if (target->hp < 0) {
        target->hp = 0;
    }
    attacker->score += damage;
    int64_t knockout = 0;
    if (!dom_alive(target)) {
        knockout = 1;
        attacker->score += 100;
        ++attacker->kos;
        ++attacker->wins;
        ++target->losses;
    }
    reg_advance(registry, 1);
    char line[MAX_TEXT];
    snprintf(line, sizeof(line),
             "OK STRIKE tick=%" PRId64 " atk=%s tgt=%s dmg=%" PRId64
             " hp=%" PRId64 " ko=%" PRId64 " score=%" PRId64,
             reg_tick(registry), attacker_id, target_id, damage, target->hp,
             knockout, attacker->score);
    res_ok(result, line);
}

void ops_step(Registry *registry, Journal *journal, const ArgList *args,
              Result *result) {
    static const char *const required[] = {"n"};
    const char *error = NULL;
    if (!lex_check_keys(args, required, MAX_ONE_ARG, required, MAX_ONE_ARG,
                        &error)) {
        res_error(result, error);
        return;
    }
    int64_t amount = 0;
    if (!lex_parse_i64(lex_get(args, "n"), 1, 50, &amount, &error)) {
        res_error(result, error);
        return;
    }
    if (!push_frame(registry, journal, result)) {
        return;
    }
    reg_advance(registry, amount);
    int64_t healed = 0;
    for (int index = 0; index < registry->count; ++index) {
        Player *player = &registry->players[index];
        if (!dom_alive(player)) {
            continue;
        }
        int64_t old_hp = player->hp;
        player->hp += amount * 2;
        if (player->hp > player->max_hp) {
            player->hp = player->max_hp;
        }
        healed += player->hp - old_hp;
    }
    char line[MAX_TEXT];
    snprintf(line, sizeof(line),
             "OK STEP n=%" PRId64 " tick=%" PRId64 " healed=%" PRId64
             " alive=%d", amount, reg_tick(registry), healed,
             reg_alive_count(registry));
    res_ok(result, line);
}

void ops_rollback(Registry *registry, Journal *journal, const ArgList *args,
                  Result *result) {
    static const char *const required[] = {"n"};
    const char *error = NULL;
    if (!lex_check_keys(args, required, MAX_ONE_ARG, required, MAX_ONE_ARG,
                        &error)) {
        res_error(result, error);
        return;
    }
    int64_t amount = 0;
    if (!lex_parse_i64(lex_get(args, "n"), 1, 1000000, &amount, &error)) {
        res_error(result, error);
        return;
    }
    const Snapshot *snapshot = jrn_undo(journal, amount, &error);
    if (snapshot == NULL) {
        res_error(result, error);
        return;
    }
    reg_restore(registry, snapshot);
    char line[MAX_TEXT];
    snprintf(line, sizeof(line),
             "OK ROLLBACK n=%" PRId64 " tick=%" PRId64 " players=%d",
             amount, reg_tick(registry), reg_count(registry));
    res_ok(result, line);
}
