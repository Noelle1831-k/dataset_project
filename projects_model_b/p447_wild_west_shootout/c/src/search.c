#include "common.h"

int64_t srch_metric(const Combatant *entity, const char *metric) {
    if (strcmp(metric, "accuracy") == 0) return entity->acc;
    if (strcmp(metric, "hp") == 0) return entity->hp;
    if (strcmp(metric, "bounty") == 0) return entity->bounty;
    if (strcmp(metric, "kills") == 0) return entity->kills;
    return dom_score(entity);
}

static int srch_primary(const Combatant *left, const Combatant *right,
                        const char *sort_field) {
    if (strcmp(sort_field, "name") == 0) {
        return strcmp(left->name, right->name);
    }
    int64_t first;
    int64_t second;
    if (strcmp(sort_field, "hp") == 0) {
        first = left->hp;
        second = right->hp;
    } else if (strcmp(sort_field, "bounty") == 0) {
        first = left->bounty;
        second = right->bounty;
    } else {
        first = dom_score(left);
        second = dom_score(right);
    }
    if (first < second) return -1;
    if (first > second) return 1;
    return 0;
}

StatusCode srch_filter(const Combatant *entities, int count, const Parsed *parsed,
                       Combatant *out, int cap, int *out_count) {
    int role_index = lex_key_index(parsed, "role");
    int weapon_index = lex_key_index(parsed, "weapon");
    int status_index = lex_key_index(parsed, "status");
    char role[16] = "";
    char weapon[16] = "";
    char status[8] = "";
    if (role_index >= 0) {
        dom_lower(role, sizeof(role), parsed->args[role_index].value);
        if (!dom_is_role(role)) return ST_ROLE;
    }
    if (weapon_index >= 0) {
        dom_lower(weapon, sizeof(weapon), parsed->args[weapon_index].value);
        if (!dom_is_weapon(weapon)) return ST_WEAPON;
    }
    if (status_index >= 0) {
        dom_lower(status, sizeof(status), parsed->args[status_index].value);
        if (strcmp(status, "up") != 0 && strcmp(status, "down") != 0) {
            return ST_BAD_ARG;
        }
    }
    int64_t low = 0;
    int64_t high = 0;
    StatusCode code = dom_read_int(parsed, "min_hp", 0, 200, true, 0, &low);
    if (code != ST_OK) return code;
    code = dom_read_int(parsed, "max_hp", 0, 200, true, 200, &high);
    if (code != ST_OK) return code;
    if (low > high) return ST_RANGE;
    int sort_index = lex_key_index(parsed, "sort");
    int order_index = lex_key_index(parsed, "order");
    char sort_field[12] = "id";
    char order[8] = "asc";
    if (sort_index >= 0) {
        dom_lower(sort_field, sizeof(sort_field), parsed->args[sort_index].value);
    }
    if (order_index >= 0) {
        dom_lower(order, sizeof(order), parsed->args[order_index].value);
    }
    if (strcmp(sort_field, "id") != 0 && strcmp(sort_field, "name") != 0
        && strcmp(sort_field, "hp") != 0 && strcmp(sort_field, "bounty") != 0
        && strcmp(sort_field, "score") != 0) {
        return ST_BAD_ARG;
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    int64_t limit = 0;
    code = dom_read_int(parsed, "limit", 1, 50, true, 20, &limit);
    if (code != ST_OK) return code;
    int total = 0;
    for (int index = 0; index < count && total < cap; ++index) {
        const Combatant *entity = &entities[index];
        if (role[0] != '\0' && strcmp(entity->role, role) != 0) continue;
        if (weapon[0] != '\0' && strcmp(entity->weapon, weapon) != 0) continue;
        if (status[0] != '\0' && strcmp(entity->status, status) != 0) continue;
        if (entity->hp < low || entity->hp > high) continue;
        dom_clone(&out[total], entity);
        ++total;
    }
    for (int index = 1; index < total; ++index) {
        Combatant moving = out[index];
        int scan = index - 1;
        while (scan >= 0 && strcmp(out[scan].ident, moving.ident) > 0) {
            out[scan + 1] = out[scan];
            --scan;
        }
        out[scan + 1] = moving;
    }
    if (strcmp(sort_field, "id") != 0 || strcmp(order, "desc") == 0) {
        for (int index = 1; index < total; ++index) {
            Combatant moving = out[index];
            int scan = index - 1;
            while (scan >= 0) {
                bool before;
                if (strcmp(sort_field, "id") == 0) {
                    before = strcmp(out[scan].ident, moving.ident) < 0;
                } else {
                    int comparison = srch_primary(&out[scan], &moving, sort_field);
                    before = strcmp(order, "asc") == 0 ? comparison > 0 : comparison < 0;
                }
                if (!before) break;
                out[scan + 1] = out[scan];
                --scan;
            }
            out[scan + 1] = moving;
        }
    }
    int result_count = total < (int)limit ? total : (int)limit;
    *out_count = result_count;
    return ST_OK;
}

StatusCode srch_leaderboard(const Combatant *entities, int count,
                            const char *metric, int64_t limit, Combatant *out,
                            int cap, int *out_count) {
    if (strcmp(metric, "hp") != 0 && strcmp(metric, "bounty") != 0
        && strcmp(metric, "accuracy") != 0 && strcmp(metric, "kills") != 0
        && strcmp(metric, "score") != 0) {
        return ST_METRIC;
    }
    int total = count < cap ? count : cap;
    for (int index = 0; index < total; ++index) {
        dom_clone(&out[index], &entities[index]);
    }
    for (int index = 1; index < total; ++index) {
        Combatant moving = out[index];
        int scan = index - 1;
        while (scan >= 0) {
            int64_t left_metric = srch_metric(&out[scan], metric);
            int64_t moving_metric = srch_metric(&moving, metric);
            bool before = false;
            if (left_metric != moving_metric) {
                before = left_metric < moving_metric;
            } else if (dom_score(&out[scan]) != dom_score(&moving)) {
                before = dom_score(&out[scan]) < dom_score(&moving);
            } else {
                before = strcmp(out[scan].ident, moving.ident) > 0;
            }
            if (!before) break;
            out[scan + 1] = out[scan];
            --scan;
        }
        out[scan + 1] = moving;
    }
    int result_count = total < (int)limit ? total : (int)limit;
    *out_count = result_count;
    return ST_OK;
}
