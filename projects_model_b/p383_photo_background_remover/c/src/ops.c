/* Stateful load/paint/mask/apply/rollback command implementations. */

#include "common.h"

void eng_init(OperationEngine *engine, Registry *registry)
{
    engine->reg = registry;
}

static void add_error(Output *out, const char *code)
{
    out_add(out, code);
}

static void commit_photo(Photo *photo)
{
    photo->version += 1;
    jrn_push(&photo->history, photo);
}

StatusCode ops_load(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t w = 0;
    int64_t h = 0;
    int64_t bg = 0;
    char line[OUT_LINE_CAP];
    if (count != 5) {
        add_error(out, ERR_SYNTAX);
        return ST_BAD_ARG;
    }
    if (!lex_id_valid(tokens[1]) || !lex_parse_range(tokens[2], 1, MAX_DIM, &w) ||
        !lex_parse_range(tokens[3], 1, MAX_DIM, &h) ||
        !lex_parse_range(tokens[4], 0, 255, &bg)) {
        add_error(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (reg_find(engine->reg, tokens[1]) != NULL) {
        add_error(out, ERR_DUP_ID);
        return ST_DUP;
    }
    Photo *photo = dom_photo_create(tokens[1], (int)w, (int)h, bg);
    if (photo == NULL || !reg_add(engine->reg, photo)) {
        dom_photo_free(photo);
        add_error(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    jrn_push(&photo->history, photo);
    snprintf(line, sizeof(line),
             "OK LOAD %s w=%" PRId64 " h=%" PRId64 " pixels=%" PRId64
             " bg=%" PRId64, photo->id, w, h, w * h, bg);
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_paint(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t x = 0;
    int64_t y = 0;
    int64_t color = 0;
    char line[OUT_LINE_CAP];
    if (count != 5) {
        add_error(out, ERR_SYNTAX);
        return ST_BAD_ARG;
    }
    bool valid_id = lex_id_valid(tokens[1]);
    Photo *photo = reg_find(engine->reg, tokens[1]);
    if (photo == NULL) {
        add_error(out, valid_id ? ERR_NO_PHOTO : ERR_BAD_ARG);
        return valid_id ? ST_NOT_FOUND : ST_BAD_ARG;
    }
    if (!lex_parse_int(tokens[2], &x) || !lex_parse_int(tokens[3], &y) ||
        !lex_parse_int(tokens[4], &color)) {
        add_error(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (!dom_inside(photo, (int)x, (int)y) || !dom_valid_color(color)) {
        add_error(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    photo->colors[dom_index(photo, (int)x, (int)y)] = color;
    commit_photo(photo);
    snprintf(line, sizeof(line),
             "OK PAINT %s x=%" PRId64 " y=%" PRId64 " c=%" PRId64
             " version=%d", photo->id, x, y, color, photo->version);
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_mask(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t x = 0;
    int64_t y = 0;
    int64_t value = 0;
    char line[OUT_LINE_CAP];
    if (count != 5) {
        add_error(out, ERR_SYNTAX);
        return ST_BAD_ARG;
    }
    bool valid_id = lex_id_valid(tokens[1]);
    Photo *photo = reg_find(engine->reg, tokens[1]);
    if (photo == NULL) {
        add_error(out, valid_id ? ERR_NO_PHOTO : ERR_BAD_ARG);
        return valid_id ? ST_NOT_FOUND : ST_BAD_ARG;
    }
    if (!lex_parse_int(tokens[2], &x) || !lex_parse_int(tokens[3], &y) ||
        !lex_parse_int(tokens[4], &value)) {
        add_error(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (!dom_inside(photo, (int)x, (int)y) || value < 0 || value > 1) {
        add_error(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    photo->masks[dom_index(photo, (int)x, (int)y)] = (int)value;
    commit_photo(photo);
    snprintf(line, sizeof(line),
             "OK MASK %s x=%" PRId64 " y=%" PRId64 " v=%" PRId64
             " subject=%d version=%d", photo->id, x, y, value,
             met_subject_count(photo), photo->version);
    out_add(out, line);
    return ST_OK;
}

static int apply_cutout(Photo *photo)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    int changed = 0;
    for (size_t i = 0; i < pixels; ++i) {
        if (photo->masks[i] == 0 && photo->colors[i] != TRANSPARENT_COLOR) {
            photo->colors[i] = TRANSPARENT_COLOR;
            changed += 1;
        }
    }
    return changed;
}

static int apply_replace(Photo *photo, int64_t color)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    int changed = 0;
    for (size_t i = 0; i < pixels; ++i) {
        if (photo->masks[i] == 0 && photo->colors[i] != color) {
            photo->colors[i] = color;
            changed += 1;
        }
    }
    return changed;
}

static int apply_refine(Photo *photo, int radius)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    int *old = (int *)malloc(pixels * sizeof(int));
    int changed = 0;
    if (old == NULL) {
        return 0;
    }
    memcpy(old, photo->masks, pixels * sizeof(int));
    for (int y = 0; y < photo->h; ++y) {
        for (int x = 0; x < photo->w; ++x) {
            if (old[dom_index(photo, x, y)] != 1) {
                continue;
            }
            bool fringe = false;
            for (int dy = -radius; dy <= radius && !fringe; ++dy) {
                for (int dx = -radius; dx <= radius; ++dx) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (dom_inside(photo, nx, ny) &&
                        old[dom_index(photo, nx, ny)] == 0) {
                        fringe = true;
                        break;
                    }
                }
            }
            if (fringe) {
                photo->masks[dom_index(photo, x, y)] = 0;
                changed += 1;
            }
        }
    }
    free(old);
    return changed;
}

StatusCode ops_apply(OperationEngine *engine, char **tokens, int count, Output *out)
{
    char mode[8];
    char line[OUT_LINE_CAP];
    if (count < 3 || count > 4) {
        add_error(out, ERR_SYNTAX);
        return ST_BAD_ARG;
    }
    bool valid_id = lex_id_valid(tokens[1]);
    Photo *photo = reg_find(engine->reg, tokens[1]);
    if (photo == NULL) {
        add_error(out, valid_id ? ERR_NO_PHOTO : ERR_BAD_ARG);
        return valid_id ? ST_NOT_FOUND : ST_BAD_ARG;
    }
    if (!dom_mode_of(tokens[2], mode)) {
        add_error(out, ERR_BAD_MODE);
        return ST_BAD_ARG;
    }
    bool has_arg = count == 4;
    int changed = 0;
    if (strcmp(mode, "CUTOUT") == 0) {
        if (has_arg) {
            add_error(out, ERR_BAD_ARG);
            return ST_BAD_ARG;
        }
        changed = apply_cutout(photo);
    } else if (strcmp(mode, "REFINE") == 0) {
        int64_t radius = 0;
        if (!has_arg || !lex_parse_range(tokens[3], 1, 8, &radius)) {
            add_error(out, ERR_BAD_ARG);
            return ST_BAD_ARG;
        }
        changed = apply_refine(photo, (int)radius);
    } else {
        int64_t color = 0;
        if (!has_arg || !lex_parse_range(tokens[3], 0, 255, &color)) {
            add_error(out, ERR_BAD_ARG);
            return ST_BAD_ARG;
        }
        changed = apply_replace(photo, color);
    }
    commit_photo(photo);
    snprintf(line, sizeof(line), "OK APPLY %s mode=%s changed=%d version=%d",
             photo->id, mode, changed, photo->version);
    out_add(out, line);
    if (met_subject_count(photo) == 0) {
        snprintf(line, sizeof(line), "ALERT EMPTY_SUBJECT %s", photo->id);
        out_add(out, line);
    }
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, char **tokens, int count, Output *out)
{
    int64_t steps = 0;
    char line[OUT_LINE_CAP];
    if (count != 3) {
        add_error(out, ERR_SYNTAX);
        return ST_BAD_ARG;
    }
    bool valid_id = lex_id_valid(tokens[1]);
    Photo *photo = reg_find(engine->reg, tokens[1]);
    if (photo == NULL) {
        add_error(out, valid_id ? ERR_NO_PHOTO : ERR_BAD_ARG);
        return valid_id ? ST_NOT_FOUND : ST_BAD_ARG;
    }
    if (!lex_parse_int(tokens[2], &steps) || steps < 1) {
        add_error(out, ERR_BAD_ARG);
        return ST_BAD_ARG;
    }
    if (!jrn_rollback(&photo->history, photo, (int)steps)) {
        add_error(out, ERR_NO_HISTORY);
        return ST_NO_HISTORY;
    }
    snprintf(line, sizeof(line),
             "OK ROLLBACK %s steps=%" PRId64 " version=%d subject=%d",
             photo->id, steps, photo->version, met_subject_count(photo));
    out_add(out, line);
    return ST_OK;
}
