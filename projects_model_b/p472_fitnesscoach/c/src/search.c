#include "common.h"

static int srch_cmp_exercise(const void *left, const void *right) {
    const Exercise *a = *(const Exercise *const *)left;
    const Exercise *b = *(const Exercise *const *)right;
    if (a->level != b->level) return a->level < b->level ? -1 : 1;
    if (a->dur != b->dur) return a->dur < b->dur ? -1 : 1;
    return strcmp(a->id, b->id);
}

static int srch_cmp_board(const void *left, const void *right) {
    const Client *a = *(const Client *const *)left;
    const Client *b = *(const Client *const *)right;
    if (a->total != b->total) return a->total > b->total ? -1 : 1;
    if (a->count != b->count) return a->count > b->count ? -1 : 1;
    return strcmp(a->id, b->id);
}

StatusCode srch_render(const Registry *reg, const Line *line, Lines *out) {
    StatusCode st = lex_require(line, "", "muscle level equip maxdur");
    if (st != ST_OK) return st;
    Muscle muscle = MUS_CHEST;
    bool any_muscle = true;
    int index = 0;
    const char *text = lex_value(line, "muscle");
    if (text != NULL && strcmp(text, "ANY") != 0) {
        st = lex_enum(line, "muscle", MUSCLE_NAMES, MUS_COUNT, &index);
        if (st != ST_OK) return st;
        muscle = (Muscle)index;
        any_muscle = false;
    }
    int64_t level = -1;
    if (lex_value(line, "level") != NULL) {
        st = lex_int(line, "level", 1, 5, &level);
        if (st != ST_OK) return st;
    }
    Equip equip = EQ_NONE;
    bool has_equip = false;
    if (lex_value(line, "equip") != NULL) {
        st = lex_enum(line, "equip", EQUIP_NAMES, 5, &index);
        if (st != ST_OK) return st;
        equip = (Equip)index;
        has_equip = true;
    }
    int64_t maxdur = -1;
    if (lex_value(line, "maxdur") != NULL) {
        st = lex_int(line, "maxdur", 0, 200, &maxdur);
        if (st != ST_OK) return st;
    }
    const Exercise *picks[MAX_EXERCISES];
    int count = 0;
    for (int i = 0; i < reg->nex; ++i) {
        const Exercise *exercise = &reg->exercises[i];
        if (!any_muscle && exercise->muscle != muscle) continue;
        if (level >= 0 && exercise->level != level) continue;
        if (has_equip && exercise->equip != equip) continue;
        if (maxdur >= 0 && exercise->dur > maxdur) continue;
        picks[count++] = &reg->exercises[i];
    }
    qsort(picks, (size_t)count, sizeof(Exercise *), srch_cmp_exercise);
    for (int i = 0; i < count; ++i) {
        out_add(out, "EX id=%s name=%s muscle=%s level=%d equip=%s dur=%d",
                picks[i]->id, picks[i]->name, dom_muscle_name(picks[i]->muscle),
                picks[i]->level, dom_equip_name(picks[i]->equip), picks[i]->dur);
    }
    out_add(out, "OK SEARCH count=%d", count);
    return ST_OK;
}

StatusCode srch_board(const Registry *reg, const Line *line, Lines *out) {
    StatusCode st = lex_require(line, "n", "goal");
    if (st != ST_OK) return st;
    int64_t limit = 0;
    st = lex_int(line, "n", 1, 20, &limit);
    if (st != ST_OK) return st;
    Goal goal = GOAL_STRENGTH;
    bool has_goal = false;
    if (lex_value(line, "goal") != NULL) {
        int index = 0;
        st = lex_enum(line, "goal", GOAL_NAMES, GOAL_COUNT, &index);
        if (st != ST_OK) return st;
        goal = (Goal)index;
        has_goal = true;
    }
    const Client *rows[MAX_CLIENTS];
    int count = 0;
    for (int i = 0; i < reg->nclients; ++i) {
        const Client *client = &reg->clients[i];
        if (client->total <= 0) continue;
        if (has_goal && client->goal != goal) continue;
        rows[count++] = &reg->clients[i];
    }
    qsort(rows, (size_t)count, sizeof(Client *), srch_cmp_board);
    int take = count < (int)limit ? count : (int)limit;
    for (int i = 0; i < take; ++i) {
        out_add(out, "RANK pos=%d id=%s goal=%s volume=%" PRId64 " sessions=%d",
                i + 1, rows[i]->id, dom_goal_name(rows[i]->goal), rows[i]->total, rows[i]->count);
    }
    out_add(out, "OK BOARD count=%d volume=%" PRId64, take, reg_total_volume(reg));
    return ST_OK;
}
