#include "common.h"

OpsContext *ops_create(RegContext *reg, JrnContext *journal) {
    OpsContext *ops = (OpsContext *)lex_calloc(1, sizeof(OpsContext));
    if (ops == NULL) {
        return NULL;
    }
    ops->reg = reg;
    ops->journal = journal;
    return ops;
}

void ops_destroy(OpsContext *ops) {
    free(ops);
}

StatusCode ops_found(OpsContext *ops, const LexArgs *args) {
    static const char *const keys[] = {"id", "name", "terrain", "grain", "gold", "troops"};
    if (lex_require(args, keys, 6) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    int64_t grain = 0;
    int64_t gold = 0;
    int64_t troops = 0;
    if (lex_nonnegative(args, "grain", INT64_C(2000000000), &grain) != STATUS_OK ||
        lex_nonnegative(args, "gold", INT64_C(2000000000), &gold) != STATUS_OK ||
        lex_positive(args, "troops", INT64_C(2000000000), &troops) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    DomTerrain terrain = DOM_TERRAIN_PLAINS;
    if (!dom_parse_terrain(lex_arg(args, "terrain"), &terrain)) {
        return STATUS_TERRAIN;
    }
    const char *id = lex_arg(args, "id");
    const char *name = lex_arg(args, "name");
    if (!dom_valid_word(id)) {
        return STATUS_ID;
    }
    if (!dom_valid_word(name)) {
        return STATUS_NAME;
    }
    if (reg_has(ops->reg, id)) {
        return STATUS_EXISTS;
    }
    DomKingdom kingdom;
    if (!dom_make_kingdom(&kingdom, id, name, terrain, grain, gold, troops)) {
        return STATUS_SYNTAX;
    }
    if (!jrn_record(ops->journal, "FOUND", ops->reg) ||
        !reg_add(ops->reg, &kingdom)) {
        dom_kingdom_destroy(&kingdom);
        return STATUS_SYNTAX;
    }
    printf("FOUND id=%s terrain=%s status=%s\n", kingdom.id,
           dom_terrain_name(kingdom.terrain), dom_status_name(kingdom.status));
    dom_kingdom_destroy(&kingdom);
    return STATUS_OK;
}

StatusCode ops_develop(OpsContext *ops, const LexArgs *args) {
    static const char *const keys[] = {"id", "sector", "amount"};
    if (lex_require(args, keys, 3) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    DomKingdom *kingdom = reg_get(ops->reg, lex_arg(args, "id"));
    if (kingdom == NULL) {
        return STATUS_NOTFOUND;
    }
    DomSector sector = DOM_SECTOR_FARM;
    if (!dom_parse_sector(lex_arg(args, "sector"), &sector)) {
        return STATUS_SECTOR;
    }
    int64_t amount = 0;
    if (lex_positive(args, "amount", 10, &amount) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    if (kingdom->status != DOM_STATUS_ACTIVE) {
        return STATUS_STATE;
    }
    const int64_t gold_cost = amount * 25;
    const int64_t grain_cost = amount * 10;
    if (kingdom->gold < gold_cost || kingdom->grain < grain_cost) {
        return STATUS_RESOURCE;
    }
    if (!jrn_record(ops->journal, "DEVELOP", ops->reg)) {
        return STATUS_SYNTAX;
    }
    kingdom->gold -= gold_cost;
    kingdom->grain -= grain_cost;
    int64_t *field = dom_sector_field(kingdom, sector);
    *field += amount;
    printf("DEVELOP id=%s sector=%s level=%" PRId64 " grain=%" PRId64
           " gold=%" PRId64 "\n",
           kingdom->id, dom_sector_name(sector), *field, kingdom->grain,
           kingdom->gold);
    return STATUS_OK;
}

StatusCode ops_recruit(OpsContext *ops, const LexArgs *args) {
    static const char *const keys[] = {"id", "amount"};
    if (lex_require(args, keys, 2) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    DomKingdom *kingdom = reg_get(ops->reg, lex_arg(args, "id"));
    if (kingdom == NULL) {
        return STATUS_NOTFOUND;
    }
    int64_t amount = 0;
    if (lex_positive(args, "amount", 50, &amount) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    if (kingdom->status != DOM_STATUS_ACTIVE) {
        return STATUS_STATE;
    }
    const int64_t gold_cost = amount * 12;
    const int64_t grain_cost = amount * 6;
    if (kingdom->gold < gold_cost || kingdom->grain < grain_cost) {
        return STATUS_RESOURCE;
    }
    if (!jrn_record(ops->journal, "RECRUIT", ops->reg)) {
        return STATUS_SYNTAX;
    }
    kingdom->gold -= gold_cost;
    kingdom->grain -= grain_cost;
    kingdom->troops += amount;
    printf("RECRUIT id=%s troops=%" PRId64 " grain=%" PRId64 " gold=%" PRId64
           "\n",
           kingdom->id, kingdom->troops, kingdom->grain, kingdom->gold);
    return STATUS_OK;
}

StatusCode ops_march(OpsContext *ops, const LexArgs *args) {
    static const char *const keys[] = {"attacker", "defender", "troops"};
    if (lex_require(args, keys, 3) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    int64_t sent = 0;
    if (lex_positive(args, "troops", INT64_C(2000000000), &sent) != STATUS_OK) {
        return STATUS_SYNTAX;
    }
    DomKingdom *attacker = reg_get(ops->reg, lex_arg(args, "attacker"));
    DomKingdom *defender = reg_get(ops->reg, lex_arg(args, "defender"));
    if (attacker == NULL || defender == NULL) {
        return STATUS_NOTFOUND;
    }
    if (strcmp(attacker->id, defender->id) == 0) {
        return STATUS_BAD_TARGET;
    }
    if (attacker->status != DOM_STATUS_ACTIVE ||
        defender->status != DOM_STATUS_ACTIVE) {
        return STATUS_STATE;
    }
    if (sent > attacker->troops) {
        return STATUS_TROOPS;
    }
    if (!jrn_record(ops->journal, "MARCH", ops->reg)) {
        return STATUS_SYNTAX;
    }
    const int64_t attack_power =
        sent * (attacker->morale + attacker->barracks * 6 +
                dom_terrain_attack(attacker->terrain) * 10);
    const int64_t defense_power =
        defender->troops * (defender->morale + defender->walls * 8 +
                            dom_terrain_defense(defender->terrain) * 10);
    const bool win = attack_power > defense_power;
    int64_t attacker_losses = 0;
    int64_t defender_losses = 0;
    int64_t loot = 0;
    if (win) {
        defender_losses = sent / 2 + 8;
        if (defender_losses > defender->troops) {
            defender_losses = defender->troops;
        }
        attacker_losses = defender->troops / 4 + 3;
        if (attacker_losses > sent) {
            attacker_losses = sent;
        }
        loot = defender_losses * 4 + 5;
        if (loot > defender->gold) {
            loot = defender->gold;
        }
        defender->gold -= loot;
        attacker->gold += loot;
        attacker->wins += 1;
        defender->losses += 1;
        attacker->morale += 4;
        if (attacker->morale > 100) {
            attacker->morale = 100;
        }
        defender->morale -= 6;
        if (defender->morale < 0) {
            defender->morale = 0;
        }
    } else {
        attacker_losses = defender->troops / 3 + 6;
        if (attacker_losses > sent) {
            attacker_losses = sent;
        }
        defender_losses = sent / 4 + 2;
        if (defender_losses > defender->troops) {
            defender_losses = defender->troops;
        }
        attacker->losses += 1;
        defender->wins += 1;
        attacker->morale -= 8;
        if (attacker->morale < 0) {
            attacker->morale = 0;
        }
        defender->morale += 3;
        if (defender->morale > 100) {
            defender->morale = 100;
        }
    }
    attacker->troops -= attacker_losses;
    defender->troops -= defender_losses;
    if (attacker->troops == 0) {
        attacker->status = DOM_STATUS_FALLEN;
    }
    if (defender->troops == 0) {
        defender->status = DOM_STATUS_FALLEN;
    }
    printf("BATTLE attacker=%s defender=%s result=%s attacker_losses=%" PRId64
           " defender_losses=%" PRId64 " loot=%" PRId64
           " attacker_troops=%" PRId64 " defender_troops=%" PRId64
           " attacker_status=%s defender_status=%s\n",
           attacker->id, defender->id, win ? "WIN" : "LOSS", attacker_losses,
           defender_losses, loot, attacker->troops, defender->troops,
           dom_status_name(attacker->status), dom_status_name(defender->status));
    return STATUS_OK;
}
