#include "app.h"

static Result mutations_reject(const char *code) {
    Result result;
    result.ok = 0;
    snprintf(result.message, sizeof(result.message), "%s", code);
    return result;
}

Result mutations_add(World *world, char tokens[][TOKEN_LEN], int count) {
    if (count != 7) {
        return mutations_reject("ARGS");
    }
    int province_id = 0;
    if (!parser_parse_positive(tokens[1], &province_id)) {
        return mutations_reject("ID");
    }
    const char *name = tokens[2];
    const char *owner = tokens[3];
    const char *terrain = tokens[4];
    int troops = 0;
    int gold = 0;
    int troops_ok = parser_parse_amount(tokens[5], &troops);
    int gold_ok = parser_parse_amount(tokens[6], &gold);
    if (!parser_is_ident(name)) {
        return mutations_reject("NAME");
    }
    if (!parser_is_ident(owner)) {
        return mutations_reject("OWNER");
    }
    if (!parser_is_terrain(terrain)) {
        return mutations_reject("TERRAIN");
    }
    if (!troops_ok || troops > store_capacity(terrain)) {
        return mutations_reject("TROOPS");
    }
    if (!gold_ok) {
        return mutations_reject("GOLD");
    }
    if (store_get(world, province_id) != NULL) {
        return mutations_reject("DUP_ID");
    }
    if (store_count(world) >= MAX_PROVINCES) {
        return mutations_reject("CAPACITY");
    }
    history_record(world);
    store_add(world, province_id, name, owner, terrain, troops, gold);
    Result result;
    result.ok = 1;
    snprintf(result.message, sizeof(result.message), "ADD %d", province_id);
    return result;
}

static Province *mutations_find_target(World *world, char tokens[][TOKEN_LEN],
                                       int count, Result *error) {
    if (count != 3) {
        *error = mutations_reject("ARGS");
        return NULL;
    }
    int province_id = 0;
    if (!parser_parse_positive(tokens[1], &province_id)) {
        *error = mutations_reject("ID");
        return NULL;
    }
    Province *province = store_get(world, province_id);
    if (province == NULL) {
        *error = mutations_reject("ID_NOT_FOUND");
        return NULL;
    }
    return province;
}

Result mutations_build(World *world, char tokens[][TOKEN_LEN], int count) {
    Result error;
    Province *province = mutations_find_target(world, tokens, count, &error);
    if (province == NULL) {
        return error;
    }
    int requested = 0;
    if (!parser_parse_positive(tokens[2], &requested)) {
        return mutations_reject("TROOPS");
    }
    int room = store_capacity(province->terrain) - province->troops;
    if (room <= 0) {
        return mutations_reject("NO_CAPACITY");
    }
    int affordable = province->gold / 3;
    int recruited = requested;
    if (room < recruited) {
        recruited = room;
    }
    if (affordable < recruited) {
        recruited = affordable;
    }
    if (recruited <= 0) {
        return mutations_reject("NO_GOLD");
    }
    int cost = recruited * 3;
    history_record(world);
    province->troops += recruited;
    province->gold -= cost;
    Result result;
    result.ok = 1;
    snprintf(result.message, sizeof(result.message),
             "BUILD %d %d %d %d %d", province->id, recruited, cost,
             province->troops, province->gold);
    return result;
}

static void mutations_power(const Province *source, const Province *target,
                            int sent, int *attack, int *defense) {
    *attack = sent * 2 + store_attack(source->terrain);
    *defense = target->troops + store_defense(target->terrain);
}

Result mutations_raid(World *world, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        return mutations_reject("ARGS");
    }
    int source_id = 0;
    int target_id = 0;
    int sent = 0;
    int source_ok = parser_parse_positive(tokens[1], &source_id);
    int target_ok = parser_parse_positive(tokens[2], &target_id);
    int sent_ok = parser_parse_positive(tokens[3], &sent);
    if (!source_ok || !target_ok) {
        return mutations_reject("ID");
    }
    if (!sent_ok) {
        return mutations_reject("TROOPS");
    }
    if (source_id == target_id) {
        return mutations_reject("SAME_OWNER");
    }
    Province *source = store_get(world, source_id);
    Province *target = store_get(world, target_id);
    if (source == NULL || target == NULL) {
        return mutations_reject("ID_NOT_FOUND");
    }
    if (strcmp(source->owner, target->owner) == 0) {
        return mutations_reject("SAME_OWNER");
    }
    if (sent > source->troops) {
        return mutations_reject("TROOPS");
    }
    int attack = 0;
    int defense = 0;
    mutations_power(source, target, sent, &attack, &defense);
    history_record(world);
    source->troops -= sent;
    const char *result_name = "lose";
    int captured = 0;
    int loot = 0;
    if (attack > defense) {
        int losses = defense / 3 + 1;
        int survivors = sent - losses;
        if (survivors < 0) {
            survivors = 0;
        }
        loot = target->gold;
        snprintf(target->owner, sizeof(target->owner), "%s", source->owner);
        target->troops = survivors;
        target->gold = 0;
        result_name = "win";
        captured = 1;
    } else {
        int losses = attack / 2;
        target->troops -= losses;
        if (target->troops < 0) {
            target->troops = 0;
        }
    }
    Result result;
    result.ok = 1;
    snprintf(result.message, sizeof(result.message),
             "RAID %d %d %s %d %d", source_id, target_id, result_name,
             captured, loot);
    return result;
}
