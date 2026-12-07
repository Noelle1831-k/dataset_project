#include "common.h"

static const char *REG_REQUIRED[] = {"id", "weapon", "armor", "rank"};
static const char *HUNT_REQUIRED[] = {"id", "monster", "tactic"};
static const char *CRAFT_REQUIRED[] = {"id", "slot", "tier"};
static const char *ROLL_REQUIRED[] = {"id", "steps"};
static const char *WEAPON_CHOICES[] = {"bone", "iron", "steel", "crystal", "dragon"};
static const char *ARMOR_CHOICES[] = {"leather", "chain", "plate", "rune", "mythic"};
static const char *TACTIC_CHOICES[] = {"strike", "trap", "ambush"};
static const char *SLOT_CHOICES[] = {"weapon", "armor"};

StatusCode ops_register(Registry *reg, const Args *args, char *out, size_t cap) {
    StatusCode status = ST_OK;
    if (!lex_require_keys(args, REG_REQUIRED, 4, NULL, 0, &status)) {
        return status;
    }
    const char *id = lex_arg(args, "id");
    if (!lex_id_valid(id)) {
        return ST_BAD_ARG;
    }
    const char *weapon = lex_literal(lex_arg(args, "weapon"), WEAPON_CHOICES, 5, &status);
    if (status != ST_OK) {
        return status;
    }
    const char *armor = lex_literal(lex_arg(args, "armor"), ARMOR_CHOICES, 5, &status);
    if (status != ST_OK) {
        return status;
    }
    int rank = (int)lex_parse_int(lex_arg(args, "rank"), 0, 5, &status);
    if (status != ST_OK) {
        return status;
    }
    if (reg_has_hunter(reg, id)) {
        return ST_DUP_ID;
    }
    Hunter hunter;
    dom_make_hunter(&hunter, id, dom_weapon_tier(weapon), dom_armor_tier(armor), rank);
    if (!reg_add_hunter(reg, &hunter)) {
        return ST_BAD_ARG;
    }
    snprintf(out, cap,
             "REGISTER %s OK weapon=%s armor=%s rank=%d score=0 coins=%" PRId64,
             id, weapon, armor, rank, hunter.coins);
    return ST_OK;
}

StatusCode ops_hunt(Registry *reg, Journal *journal, const Args *args,
                    char *out, size_t cap) {
    StatusCode status = ST_OK;
    if (!lex_require_keys(args, HUNT_REQUIRED, 3, NULL, 0, &status)) {
        return status;
    }
    const char *id = lex_arg(args, "id");
    const char *monster_id = lex_arg(args, "monster");
    if (!lex_id_valid(id) || !lex_id_valid(monster_id)) {
        return ST_BAD_ARG;
    }
    const char *tactic = lex_literal(lex_arg(args, "tactic"), TACTIC_CHOICES, 3, &status);
    if (status != ST_OK) {
        return status;
    }
    Hunter *hunter = reg_find_hunter(reg, id);
    if (hunter == NULL) {
        return ST_NO_HUNTER;
    }
    const Monster *monster = reg_find_monster(reg, monster_id);
    if (monster == NULL) {
        return ST_NO_MONSTER;
    }
    int64_t attack = dom_attack(hunter, tactic);
    bool won = false;
    int64_t score_gain = 0;
    int64_t coin_gain = 0;
    dom_hunt_rewards(hunter, monster, tactic, &won, &score_gain, &coin_gain);
    jrn_record(journal, hunter, JRN_HUNT, score_gain);
    hunter->score += score_gain;
    hunter->coins += coin_gain;
    hunter->hunts += 1;
    hunter->rank = dom_rank_after_hunt(hunter->rank, hunter->hunts);
    snprintf(out, cap,
             "HUNT %s %s monster=%s attack=%" PRId64 " threat=%" PRId64
             " gain=%" PRId64 " score=%" PRId64 " coins=%" PRId64
             " hunts=%d rank=%d",
             id, won ? "WIN" : "LOSS", monster_id, attack, monster->threat,
             score_gain, hunter->score, hunter->coins, hunter->hunts, hunter->rank);
    return ST_OK;
}

StatusCode ops_craft(Registry *reg, Journal *journal, const Args *args,
                     char *out, size_t cap) {
    StatusCode status = ST_OK;
    if (!lex_require_keys(args, CRAFT_REQUIRED, 3, NULL, 0, &status)) {
        return status;
    }
    const char *id = lex_arg(args, "id");
    if (!lex_id_valid(id)) {
        return ST_BAD_ARG;
    }
    const char *slot = lex_literal(lex_arg(args, "slot"), SLOT_CHOICES, 2, &status);
    if (status != ST_OK) {
        return status;
    }
    int tier = (int)lex_parse_int(lex_arg(args, "tier"), 1, 5, &status);
    if (status != ST_OK) {
        return status;
    }
    Hunter *hunter = reg_find_hunter(reg, id);
    if (hunter == NULL) {
        return ST_NO_HUNTER;
    }
    int current = strcmp(slot, "weapon") == 0 ? hunter->weapon : hunter->armor;
    if (tier <= current) {
        return ST_TIER;
    }
    int64_t cost = (int64_t)(tier - current) * 150;
    if (hunter->coins < cost) {
        return ST_COINS;
    }
    jrn_record(journal, hunter, JRN_CRAFT, 0);
    hunter->coins -= cost;
    if (strcmp(slot, "weapon") == 0) {
        hunter->weapon = tier;
    } else {
        hunter->armor = tier;
    }
    snprintf(out, cap, "CRAFT %s OK slot=%s tier=%d cost=%" PRId64
             " coins=%" PRId64, id, slot, tier, cost, hunter->coins);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const Args *args,
                        char *out, size_t cap) {
    StatusCode status = ST_OK;
    if (!lex_require_keys(args, ROLL_REQUIRED, 2, NULL, 0, &status)) {
        return status;
    }
    const char *id = lex_arg(args, "id");
    if (!lex_id_valid(id)) {
        return ST_BAD_ARG;
    }
    int steps = (int)lex_parse_int(lex_arg(args, "steps"), 1, 1000, &status);
    if (status != ST_OK) {
        return status;
    }
    Hunter *hunter = reg_find_hunter(reg, id);
    if (hunter == NULL) {
        return ST_NO_HUNTER;
    }
    int actual = 0;
    int removed = 0;
    status = jrn_rollback(journal, hunter, steps, &actual, &removed);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap,
             "ROLLBACK %s OK steps=%d removed=%d weapon=%s armor=%s rank=%d"
             " hunts=%d score=%" PRId64 " coins=%" PRId64,
             id, actual, removed, dom_weapon_name(hunter->weapon),
             dom_armor_name(hunter->armor), hunter->rank, hunter->hunts,
             hunter->score, hunter->coins);
    return ST_OK;
}
