#include "common.h"

static int unit_order(const Unit *left, const Unit *right, const char *mode) {
    if (strcmp(mode, "hp_desc") == 0 && left->hp != right->hp) {
        return left->hp > right->hp ? -1 : 1;
    }
    if (strcmp(mode, "hp_asc") == 0 && left->hp != right->hp) {
        return left->hp < right->hp ? -1 : 1;
    }
    if (strcmp(mode, "atk_desc") == 0 && left->atk != right->atk) {
        return left->atk > right->atk ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_units_report(Registry *reg, const Parsed *parsed,
                             char out[][LINE_CAP], int cap, int *line_count) {
    static const char *allowed[] = {
        "mode", "side", "status", "kind", "minhp", "maxhp", "sort", "limit"
    };
    if (!lex_only(parsed, allowed, 8)) {
        return ST_SYNTAX;
    }
    const char *side = lex_get(parsed, "side");
    const char *status = lex_get(parsed, "status");
    const char *kind = lex_get(parsed, "kind");
    if (side == NULL) {
        side = "all";
    }
    if (status == NULL) {
        status = "all";
    }
    if (kind == NULL) {
        kind = "all";
    }
    if ((strcmp(side, "all") != 0 && !dom_valid_side(side)) ||
        (strcmp(status, "all") != 0 && !dom_valid_status(status)) ||
        (strcmp(kind, "all") != 0 && !dom_valid_kind(kind))) {
        return ST_BAD_ARG;
    }
    int minhp = 0;
    int maxhp = 999;
    int limit = 100;
    StatusCode check = lex_int(parsed, "minhp", &minhp, false, 0, 0, 999);
    if (check != ST_OK) {
        return check;
    }
    check = lex_int(parsed, "maxhp", &maxhp, false, 999, 0, 999);
    if (check != ST_OK) {
        return check;
    }
    if (minhp > maxhp) {
        return ST_BAD_ARG;
    }
    const char *mode = lex_get(parsed, "sort");
    if (mode == NULL) {
        mode = "id_asc";
    }
    if (strcmp(mode, "id_asc") != 0 && strcmp(mode, "hp_desc") != 0 &&
        strcmp(mode, "hp_asc") != 0 && strcmp(mode, "atk_desc") != 0) {
        return ST_BAD_ARG;
    }
    check = lex_int(parsed, "limit", &limit, false, 100, 1, 100);
    if (check != ST_OK) {
        return check;
    }
    Unit *selected[MAX_UNITS];
    int count = 0;
    for (int index = 0; index < reg->count; ++index) {
        Unit *unit = &reg->units[index];
        if ((strcmp(side, "all") == 0 || strcmp(unit->side, side) == 0) &&
            (strcmp(status, "all") == 0 || strcmp(unit->status, status) == 0) &&
            (strcmp(kind, "all") == 0 || strcmp(unit->kind, kind) == 0) &&
            unit->hp >= minhp && unit->hp <= maxhp) {
            selected[count++] = unit;
        }
    }
    for (int index = 1; index < count; ++index) {
        Unit *value = selected[index];
        int position = index - 1;
        while (position >= 0 && unit_order(selected[position], value, mode) > 0) {
            selected[position + 1] = selected[position];
            position -= 1;
        }
        selected[position + 1] = value;
    }
    *line_count = 0;
    if (count == 0) {
        snprintf(out[0], LINE_CAP, "EMPTY units");
        *line_count = 1;
        return ST_OK;
    }
    for (int index = 0; index < count && index < limit && index < cap; ++index) {
        dom_render(selected[index], out[index], LINE_CAP);
        *line_count += 1;
    }
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, const Parsed *parsed,
                            char out[][LINE_CAP], int cap, int *line_count) {
    static const char *allowed[] = {"mode", "limit"};
    if (!lex_only(parsed, allowed, 2)) {
        return ST_SYNTAX;
    }
    int limit = 2;
    StatusCode check = lex_int(parsed, "limit", &limit, false, 2, 1, 2);
    if (check != ST_OK) {
        return check;
    }
    const char *sides[2] = {"blue", "red"};
    int64_t blue_score = reg->totals[0].score;
    int64_t red_score = reg->totals[1].score;
    if (red_score > blue_score) {
        sides[0] = "red";
        sides[1] = "blue";
    }
    *line_count = 0;
    for (int index = 0; index < 2 && index < limit && index < cap; ++index) {
        int side_index = reg_side_index(sides[index]);
        SideTotal *total = &reg->totals[side_index];
        snprintf(out[index], LINE_CAP,
                 "SIDE side=%s score=%" PRId64 " kills=%d damage=%" PRId64 " active=%d",
                 sides[index], total->score, total->kills, total->damage,
                 reg_active_count(reg, sides[index]));
        *line_count += 1;
    }
    return ST_OK;
}
