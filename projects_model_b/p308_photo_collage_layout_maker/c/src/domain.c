#include "common.h"

#define MAX_SIDE INT64_C(10000)
#define MAX_SLOTS INT64_C(64)
#define MAX_BORDER INT64_C(32)

static const char *EFFECTS[] = {"none", "mono", "warm", "cool", "vignette"};

bool dom_effect_valid(const char *effect) {
    size_t index = 0;
    for (; index < sizeof(EFFECTS) / sizeof(EFFECTS[0]); ++index) {
        if (strcmp(effect, EFFECTS[index]) == 0) {
            return true;
        }
    }
    return false;
}

int64_t dom_photo_area(const Photo *photo) {
    return photo->w * photo->h;
}

int64_t dom_canvas_area(const Template *layout) {
    return layout->canvas_w * layout->canvas_h;
}

void dom_frame_text(const Photo *photo, char *out, size_t cap) {
    snprintf(out, cap, "%" PRId64 ",%" PRId64 ",%" PRId64 ",%" PRId64,
             photo->x, photo->y, photo->w, photo->h);
}

StatusCode dom_check_frame(int64_t x, int64_t y, int64_t w, int64_t h,
                           int64_t canvas_w, int64_t canvas_h) {
    if (x < 0 || y < 0 || w < 1 || h < 1) {
        return ST_BAD_ARG;
    }
    if (x + w > canvas_w || y + h > canvas_h) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_make_template(const Command *command, Template *layout) {
    const char *id = NULL;
    const char *name = NULL;
    const char *canvas = NULL;
    const char *capacity = NULL;
    int64_t canvas_w = 0;
    int64_t canvas_h = 0;
    StatusCode status = lex_require(command, "id,name,canvas", "capacity");
    if (status != ST_OK) {
        return status;
    }
    id = lex_get(command, "id");
    name = lex_get(command, "name");
    canvas = lex_get(command, "canvas");
    capacity = lex_get(command, "capacity");
    if (lex_ident(id) != ST_OK || lex_ident(name) != ST_OK) {
        return ST_BAD_ARG;
    }
    status = lex_pair(canvas, 1, MAX_SIDE, &canvas_w, &canvas_h);
    if (status != ST_OK) {
        return status;
    }
    memset(layout, 0, sizeof(*layout));
    strcpy(layout->id, id);
    strcpy(layout->name, name);
    layout->canvas_w = canvas_w;
    layout->canvas_h = canvas_h;
    layout->capacity = 4;
    if (capacity != NULL) {
        status = lex_int(capacity, 1, MAX_SLOTS, &layout->capacity);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

StatusCode dom_make_photo(const Command *command, const Template *layout,
                          Photo *photo) {
    const char *id = NULL;
    const char *template_id = NULL;
    const char *slot = NULL;
    const char *x = NULL;
    const char *y = NULL;
    const char *w = NULL;
    const char *h = NULL;
    StatusCode status = lex_require(command, "id,template,slot,x,y,w,h", NULL);
    if (status != ST_OK) {
        return status;
    }
    id = lex_get(command, "id");
    template_id = lex_get(command, "template");
    if (strcmp(template_id, layout->id) != 0 || lex_ident(id) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(photo, 0, sizeof(*photo));
    strcpy(photo->id, id);
    strcpy(photo->template_id, layout->id);
    strcpy(photo->effect, "none");
    slot = lex_get(command, "slot");
    x = lex_get(command, "x");
    y = lex_get(command, "y");
    w = lex_get(command, "w");
    h = lex_get(command, "h");
    status = lex_int(slot, 1, layout->capacity, &photo->slot);
    if (status != ST_OK) return status;
    status = lex_int(x, 0, MAX_SIDE, &photo->x);
    if (status != ST_OK) return status;
    status = lex_int(y, 0, MAX_SIDE, &photo->y);
    if (status != ST_OK) return status;
    status = lex_int(w, 1, MAX_SIDE, &photo->w);
    if (status != ST_OK) return status;
    status = lex_int(h, 1, MAX_SIDE, &photo->h);
    if (status != ST_OK) return status;
    return dom_check_frame(photo->x, photo->y, photo->w, photo->h,
                           layout->canvas_w, layout->canvas_h);
}

StatusCode dom_adjust_photo(const Photo *source, const Command *command,
                            Photo *out) {
    StatusCode status = lex_require(command, "id", "x,y,w,h");
    if (status != ST_OK) return status;
    if (!lex_has(command, "x") && !lex_has(command, "y") &&
        !lex_has(command, "w") && !lex_has(command, "h")) {
        return ST_BAD_ARG;
    }
    *out = *source;
    if (lex_has(command, "x") &&
        lex_int(lex_get(command, "x"), 0, MAX_SIDE, &out->x) != ST_OK) {
        return lex_int(lex_get(command, "x"), 0, MAX_SIDE, &out->x);
    }
    if (lex_has(command, "y") &&
        lex_int(lex_get(command, "y"), 0, MAX_SIDE, &out->y) != ST_OK) {
        return lex_int(lex_get(command, "y"), 0, MAX_SIDE, &out->y);
    }
    if (lex_has(command, "w") &&
        lex_int(lex_get(command, "w"), 1, MAX_SIDE, &out->w) != ST_OK) {
        return lex_int(lex_get(command, "w"), 1, MAX_SIDE, &out->w);
    }
    if (lex_has(command, "h") &&
        lex_int(lex_get(command, "h"), 1, MAX_SIDE, &out->h) != ST_OK) {
        return lex_int(lex_get(command, "h"), 1, MAX_SIDE, &out->h);
    }
    return ST_OK;
}

StatusCode dom_style_photo(const Photo *source, const Command *command,
                           Photo *out) {
    const char *border = NULL;
    const char *effect = NULL;
    StatusCode status = lex_require(command, "id,border,effect", NULL);
    if (status != ST_OK) return status;
    border = lex_get(command, "border");
    effect = lex_get(command, "effect");
    *out = *source;
    status = lex_int(border, 0, MAX_BORDER, &out->border);
    if (status != ST_OK) return status;
    strncpy(out->effect, effect, sizeof(out->effect) - 1);
    out->effect[sizeof(out->effect) - 1] = '\0';
    for (size_t index = 0; out->effect[index] != '\0'; ++index) {
        out->effect[index] = (char)tolower((unsigned char)out->effect[index]);
    }
    if (!dom_effect_valid(out->effect)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}
