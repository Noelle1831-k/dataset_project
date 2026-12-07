#include "common.h"

static StatusCode from_lex(LexCode code) {
    return code == LEX_RANGE ? ST_RANGE : ST_BAD_ARG;
}

void ops_init(Engine *eng) {
    reg_init(&eng->reg);
    jrn_init(&eng->log);
}

void ops_free(Engine *eng) {
    reg_free(&eng->reg);
    jrn_free(&eng->log);
}

static StatusCode cmd_layout(Engine *eng, Token *tok, StrList *out) {
    char ids[1][ID_LIMIT + 1];
    int64_t nums[2];
    Range ranges[2] = {{1, 8192}, {1, 8192}};
    char buf[LINE_CAP];
    LexCode code = lex_decode_operands(tok->args, tok->argc, 1, ids, nums, ranges, 2);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    if (reg_create(&eng->reg, ids[0], (int)nums[0], (int)nums[1]) == NULL) {
        return ST_EXISTS;
    }
    jrn_forget(&eng->log, ids[0]);
    snprintf(buf, sizeof(buf), "OK LAYOUT %s canvas=%" PRId64 "x%" PRId64,
             ids[0], nums[0], nums[1]);
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

static StatusCode cmd_place(Engine *eng, Token *tok, StrList *out) {
    char ids[2][ID_LIMIT + 1];
    int64_t nums[4];
    Range ranges[4] = {{0, 8191}, {0, 8191}, {1, 8192}, {1, 8192}};
    Layout *layout;
    Frame frame;
    char buf[LINE_CAP];
    int x;
    int y;
    int w;
    int h;
    int slot;
    LexCode code = lex_decode_operands(tok->args, tok->argc, 2, ids, nums, ranges, 4);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    if (reg_has(layout, ids[1])) {
        return ST_DUPLICATE;
    }
    x = (int)nums[0];
    y = (int)nums[1];
    w = (int)nums[2];
    h = (int)nums[3];
    if (!dom_fits(layout, x, y, w, h)) {
        return ST_BOUNDS;
    }
    slot = dom_first_free_zorder(layout);
    if (slot < 0) {
        return ST_ZORDER;
    }
    frame = dom_frame(ids[1], x, y, w, h, 0, slot);
    jrn_record(&eng->log, ids[0], "PLACE", &layout->frames);
    reg_put(layout, &frame);
    reg_touch(&eng->reg);
    snprintf(buf, sizeof(buf),
             "OK PLACE %s %s x=%d y=%d w=%d h=%d border=0 z=%d area=%" PRId64,
             ids[0], ids[1], x, y, w, h, slot, dom_area(&frame));
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

static StatusCode cmd_move(Engine *eng, Token *tok, StrList *out) {
    char ids[2][ID_LIMIT + 1];
    int64_t nums[2];
    Range ranges[2] = {{0, 8191}, {0, 8191}};
    Layout *layout;
    Frame *frame;
    Frame moved;
    char buf[LINE_CAP];
    LexCode code = lex_decode_operands(tok->args, tok->argc, 2, ids, nums, ranges, 2);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    frame = reg_find(layout, ids[1]);
    if (frame == NULL) {
        return ST_FRAME_NOT_FOUND;
    }
    if (!dom_fits(layout, (int)nums[0], (int)nums[1], frame->w, frame->h)) {
        return ST_BOUNDS;
    }
    moved = dom_frame(ids[1], (int)nums[0], (int)nums[1], frame->w, frame->h,
                      frame->border, frame->zorder);
    jrn_record(&eng->log, ids[0], "MOVE", &layout->frames);
    reg_put(layout, &moved);
    reg_touch(&eng->reg);
    snprintf(buf, sizeof(buf), "OK MOVE %s %s x=%" PRId64 " y=%" PRId64,
             ids[0], ids[1], nums[0], nums[1]);
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

static StatusCode cmd_style(Engine *eng, Token *tok, StrList *out) {
    char ids[2][ID_LIMIT + 1];
    int64_t nums[2];
    Range ranges[2] = {{0, 64}, {0, 99}};
    Layout *layout;
    Frame *frame;
    Frame styled;
    char buf[LINE_CAP];
    LexCode code = lex_decode_operands(tok->args, tok->argc, 2, ids, nums, ranges, 2);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    frame = reg_find(layout, ids[1]);
    if (frame == NULL) {
        return ST_FRAME_NOT_FOUND;
    }
    if (dom_zorder_used(layout, (int)nums[1], ids[1])) {
        return ST_ZORDER;
    }
    styled = dom_frame(ids[1], frame->x, frame->y, frame->w, frame->h,
                       (int)nums[0], (int)nums[1]);
    jrn_record(&eng->log, ids[0], "STYLE", &layout->frames);
    reg_put(layout, &styled);
    reg_touch(&eng->reg);
    snprintf(buf, sizeof(buf), "OK STYLE %s %s border=%" PRId64 " z=%" PRId64,
             ids[0], ids[1], nums[0], nums[1]);
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

static StatusCode cmd_remove(Engine *eng, Token *tok, StrList *out) {
    char ids[2][ID_LIMIT + 1];
    int64_t nums[1];
    Layout *layout;
    char buf[LINE_CAP];
    LexCode code = lex_decode_operands(tok->args, tok->argc, 2, ids, nums, NULL, 0);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    if (reg_find(layout, ids[1]) == NULL) {
        return ST_FRAME_NOT_FOUND;
    }
    jrn_record(&eng->log, ids[0], "REMOVE", &layout->frames);
    reg_drop(layout, ids[1]);
    reg_touch(&eng->reg);
    snprintf(buf, sizeof(buf), "OK REMOVE %s %s frames=%d", ids[0], ids[1], reg_count(layout));
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

static StatusCode cmd_rollback(Engine *eng, Token *tok, StrList *out) {
    char ids[1][ID_LIMIT + 1];
    int64_t nums[1];
    Layout *layout;
    Snapshot snap;
    char buf[LINE_CAP];
    LexCode code = lex_decode_operands(tok->args, tok->argc, 1, ids, nums, NULL, 0);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    if (!jrn_undo(&eng->log, ids[0], &snap)) {
        return ST_EMPTY;
    }
    layout->frames = snap.frames;
    reg_touch(&eng->reg);
    snprintf(buf, sizeof(buf), "OK ROLLBACK %s frames=%d action=%s",
             ids[0], reg_count(layout), snap.kind);
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

static StatusCode cmd_inspect(Engine *eng, Token *tok, StrList *out) {
    char ids[2][ID_LIMIT + 1];
    int64_t nums[1];
    Layout *layout;
    Frame *frame;
    char buf[LINE_CAP];
    LexCode code = lex_decode_operands(tok->args, tok->argc, 2, ids, nums, NULL, 0);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    frame = reg_find(layout, ids[1]);
    if (frame == NULL) {
        return ST_FRAME_NOT_FOUND;
    }
    met_format_frame(ids[0], frame, buf, sizeof(buf));
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

static StatusCode cmd_fit(Engine *eng, Token *tok, StrList *out) {
    char ids[1][ID_LIMIT + 1];
    int64_t nums[1];
    Range ranges[1] = {{0, MAX_VISIBLE_RANKS}};
    const Frame *ranked[MAX_VISIBLE_RANKS];
    Layout *layout;
    char buf[LINE_CAP];
    int shown;
    LexCode code = lex_decode_operands(tok->args, tok->argc, 1, ids, nums, ranges, 1);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    met_format_fit(layout, buf, sizeof(buf));
    sl_push(out, buf);
    shown = srch_rank(layout->frames.items, layout->frames.count, (int)nums[0], ranked);
    for (int i = 0; i < shown; ++i) {
        met_format_rank(i + 1, ranked[i], buf, sizeof(buf));
        sl_push(out, buf);
    }
    return ST_OK;
}

static StatusCode cmd_report(Engine *eng, Token *tok, StrList *out) {
    char ids[1][ID_LIMIT + 1];
    int64_t nums[1];
    Layout *layout;
    const Frame *hero;
    int bordered;
    char buf[LINE_CAP];
    LexCode code = lex_decode_operands(tok->args, tok->argc, 1, ids, nums, NULL, 0);
    if (code != LEX_OK) {
        return from_lex(code);
    }
    layout = reg_get(&eng->reg, ids[0]);
    if (layout == NULL) {
        return ST_LAYOUT_NOT_FOUND;
    }
    bordered = srch_count_bordered(layout->frames.items, layout->frames.count);
    hero = srch_largest(layout->frames.items, layout->frames.count);
    met_format_report(layout, bordered, hero, buf, sizeof(buf));
    return sl_push(out, buf) ? ST_OK : ST_BAD_ARG;
}

StatusCode ops_handle(Engine *eng, Token *tok, StrList *out) {
    if (strcmp(tok->verb, "EXIT") == 0 || strcmp(tok->verb, "QUIT") == 0) {
        return ST_STOP;
    }
    if (strcmp(tok->verb, "LAYOUT") == 0) {
        return cmd_layout(eng, tok, out);
    }
    if (strcmp(tok->verb, "PLACE") == 0) {
        return cmd_place(eng, tok, out);
    }
    if (strcmp(tok->verb, "MOVE") == 0) {
        return cmd_move(eng, tok, out);
    }
    if (strcmp(tok->verb, "STYLE") == 0) {
        return cmd_style(eng, tok, out);
    }
    if (strcmp(tok->verb, "REMOVE") == 0) {
        return cmd_remove(eng, tok, out);
    }
    if (strcmp(tok->verb, "ROLLBACK") == 0) {
        return cmd_rollback(eng, tok, out);
    }
    if (strcmp(tok->verb, "INSPECT") == 0) {
        return cmd_inspect(eng, tok, out);
    }
    if (strcmp(tok->verb, "FIT") == 0) {
        return cmd_fit(eng, tok, out);
    }
    if (strcmp(tok->verb, "REPORT") == 0) {
        return cmd_report(eng, tok, out);
    }
    return ST_SYNTAX;
}

const char *ops_status_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG:
            return "ARGS";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_RANGE:
            return "RANGE";
        case ST_LAYOUT_NOT_FOUND:
            return "LAYOUT_NOT_FOUND";
        case ST_FRAME_NOT_FOUND:
            return "FRAME_NOT_FOUND";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_BOUNDS:
            return "BOUNDS";
        case ST_ZORDER:
            return "ZORDER";
        case ST_EXISTS:
            return "LAYOUT_EXISTS";
        case ST_EMPTY:
            return "ROLLBACK_EMPTY";
        default:
            return "OK";
    }
}
