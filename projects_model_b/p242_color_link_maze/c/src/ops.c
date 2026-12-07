#include "common.h"

void ops_init(Engine *engine, char **tokens, int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int64_t width = 0, height = 0;
    if (!lex_int(tokens[1], 1, MAX_DIM, &width) ||
        !lex_int(tokens[2], 1, MAX_DIM, &height)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    reg_reset(engine->registry, (int)width, (int)height);
    jrn_clear(engine->journal);
    snprintf(out, cap, "OK INIT W=%" PRId64 " H=%" PRId64, width, height);
}

void ops_place(Engine *engine, char **tokens, int count, char *out, size_t cap) {
    if (count != 5) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int id = 0, row = 0, col = 0;
    if (!lex_id(tokens[1], &id)) {
        snprintf(out, cap, "ERR ID");
        return;
    }
    int color = dom_parse_color(tokens[2]);
    if (color < 0) {
        snprintf(out, cap, "ERR COLOR");
        return;
    }
    if (!lex_pos(tokens[3], &row) || !lex_pos(tokens[4], &col)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    Registry *reg = engine->registry;
    if (!dom_in_bounds(row, col, reg->width, reg->height)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (reg_find(reg, id) != NULL) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    if (reg_occupied(reg, row, col)) {
        snprintf(out, cap, "ERR OCCUPIED");
        return;
    }
    jrn_record(engine->journal, "PLACE", reg);
    reg_add_block(reg, dom_make_block(id, color, row, col));
    snprintf(out, cap, "OK PLACE id=%d color=%s cell=%d,%d",
             id, dom_color_name(color), row, col);
}

void ops_link(Engine *engine, char **tokens, int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int first = 0, second = 0;
    if (!lex_id(tokens[1], &first) || !lex_id(tokens[2], &second)) {
        snprintf(out, cap, "ERR ID");
        return;
    }
    Registry *reg = engine->registry;
    Block *a = reg_find(reg, first);
    Block *b = reg_find(reg, second);
    if (a == NULL || b == NULL) {
        snprintf(out, cap, "ERR UNKNOWN_BLOCK");
        return;
    }
    if (first == second) {
        snprintf(out, cap, "ERR SELF_LINK");
        return;
    }
    if (a->color != b->color) {
        snprintf(out, cap, "ERR COLOR_MISMATCH");
        return;
    }
    if (!dom_adjacent(a, b)) {
        snprintf(out, cap, "ERR NOT_ADJACENT");
        return;
    }
    int lo = first < second ? first : second;
    int hi = first < second ? second : first;
    if (reg_has_link(reg, lo, hi)) {
        snprintf(out, cap, "ERR DUP_LINK");
        return;
    }
    jrn_record(engine->journal, "LINK", reg);
    reg_add_link(reg, dom_make_link(lo, hi, a->color));
    snprintf(out, cap, "OK LINK a=%d b=%d color=%s", lo, hi, dom_color_name(a->color));
}

void ops_undo(Engine *engine, char **tokens, int count, char *out, size_t cap) {
    (void)tokens;
    if (count != 1) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    char action[16];
    if (!jrn_undo(engine->journal, engine->registry, action, sizeof(action))) {
        snprintf(out, cap, "ERR EMPTY");
        return;
    }
    snprintf(out, cap, "OK UNDO action=%s remaining=%d", action, jrn_size(engine->journal));
}
