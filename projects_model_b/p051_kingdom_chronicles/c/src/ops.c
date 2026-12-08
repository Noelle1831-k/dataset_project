#include "common.h"

StatusCode ops_found(Registry *registry, Journal *journal, const char *kid, const char *house,
                     int64_t gold, int64_t grain) {
    if (reg_has(registry, kid)) {
        return ST_DUP;
    }
    Kingdom kingdom;
    StatusCode status = dom_make_kingdom(&kingdom, kid, house, gold, grain);
    if (status != ST_OK) {
        return status;
    }
    jrn_capture(journal, kid, NULL, JRN_FOUND, registry->turn);
    status = reg_add(registry, &kingdom);
    if (status != ST_OK) {
        return status;
    }
    registry->turn += 1;
    printf("OK FOUND id=%s score=%" PRId64 "\n", kid, dom_score(&kingdom));
    return ST_OK;
}

StatusCode ops_develop(Registry *registry, Journal *journal, const char *kid, const char *asset) {
    Kingdom *kingdom = reg_get(registry, kid);
    if (kingdom == NULL) {
        return ST_NOT_FOUND;
    }
    int slot = dom_asset_index(asset);
    if (slot < 0) {
        return ST_NOT_FOUND;
    }
    int64_t level = kingdom->assets[slot];
    if (level >= MAX_LEVEL) {
        return ST_LIMIT;
    }
    int64_t cost = dom_develop_cost(level);
    if (kingdom->gold < cost) {
        return ST_FUNDS;
    }
    Kingdom before = *kingdom;
    jrn_capture(journal, kid, &before, JRN_DEVELOP, registry->turn);
    kingdom->gold -= cost;
    kingdom->assets[slot] = level + 1;
    registry->turn += 1;
    printf("OK DEVELOP id=%s asset=%s level=%" PRId64 " gold=%" PRId64 "\n", kid,
           ASSET_NAMES[slot], level + 1, kingdom->gold);
    return ST_OK;
}

StatusCode ops_recruit(Registry *registry, Journal *journal, const char *kid, int64_t troops) {
    Kingdom *kingdom = reg_get(registry, kid);
    if (kingdom == NULL) {
        return ST_NOT_FOUND;
    }
    if (kingdom->troops + troops > MAX_TROOPS) {
        return ST_LIMIT;
    }
    int64_t gold_cost = dom_recruit_gold(troops);
    int64_t grain_cost = dom_recruit_grain(troops);
    if (kingdom->gold < gold_cost || kingdom->grain < grain_cost) {
        return ST_FUNDS;
    }
    Kingdom before = *kingdom;
    jrn_capture(journal, kid, &before, JRN_RECRUIT, registry->turn);
    kingdom->gold -= gold_cost;
    kingdom->grain -= grain_cost;
    kingdom->troops += troops;
    registry->turn += 1;
    printf("OK RECRUIT id=%s troops=%" PRId64 " gold=%" PRId64 " grain=%" PRId64 "\n", kid,
           kingdom->troops, kingdom->gold, kingdom->grain);
    return ST_OK;
}

StatusCode ops_march(Registry *registry, Journal *journal, const char *kid, int index,
                     const char *territory, int64_t sent) {
    Kingdom *kingdom = reg_get(registry, kid);
    if (kingdom == NULL) {
        return ST_NOT_FOUND;
    }
    if (sent < MIN_MARCH) {
        return ST_RANGE;
    }
    if (kingdom->troops < sent) {
        return ST_LIMIT;
    }
    Kingdom before = *kingdom;
    jrn_capture(journal, kid, &before, JRN_MARCH, registry->turn);
    int64_t power = dom_march_power(sent, kingdom->assets[1], kingdom->assets[3]);
    int64_t garrison = dom_garrison_for(index);
    bool victory = power > garrison;
    int64_t casualties = victory ? sent / 4 : sent / 2;
    kingdom->troops -= casualties;
    if (victory) {
        kingdom->held[index] = true;
        kingdom->gold += (int64_t)index * 10;
        kingdom->grain += (int64_t)index * 5;
    }
    kingdom->active = kingdom->troops > 0 || kingdom->gold > 0;
    registry->turn += 1;
    printf("OK MARCH id=%s target=%s result=%s casualties=%" PRId64 " troops=%" PRId64
           " territories=%d\n", kid, territory, victory ? "VICTORY" : "DEFEAT", casualties,
           kingdom->troops, dom_holdings(kingdom));
    return ST_OK;
}
