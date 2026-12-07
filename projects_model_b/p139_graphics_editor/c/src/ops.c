#include "common.h"

static StatusCode finish(Image *image, const char *operation, int64_t first,
                         int64_t second, char *output, size_t cap) {
    dom_stamp(image, operation, first, second);
    snprintf(output, cap,
             "OK EDIT id=%s rev=%" PRId64 " op=%s w=%" PRId64 " h=%" PRId64,
             image->id, image->revision, operation, image->width, image->height);
    return ST_OK;
}

static StatusCode crop(OperationEngine *engine, Image *image,
                       char tokens[][TOKEN_LEN], int count, char *output,
                       size_t cap) {
    (void)count;
    int64_t width = 0;
    int64_t height = 0;
    if (!lex_int(tokens[3], &width) || !lex_int(tokens[4], &height)) return ST_TYPE;
    if (!dom_in_range(width, 1, image->width) ||
        !dom_in_range(height, 1, image->height)) return ST_STATE;
    jrn_record(engine->journal, image);
    image->width = width;
    image->height = height;
    return finish(image, "CROP", width, height, output, cap);
}

static StatusCode resize(OperationEngine *engine, Image *image,
                         char tokens[][TOKEN_LEN], int count, char *output,
                         size_t cap) {
    (void)count;
    int64_t width = 0;
    int64_t height = 0;
    if (!lex_int(tokens[3], &width) || !lex_int(tokens[4], &height)) return ST_TYPE;
    if (!dom_in_range(width, 1, MAX_DIM) || !dom_in_range(height, 1, MAX_DIM)) {
        return ST_RANGE;
    }
    jrn_record(engine->journal, image);
    image->width = width;
    image->height = height;
    return finish(image, "RESIZE", width, height, output, cap);
}

static StatusCode rotate(OperationEngine *engine, Image *image,
                         char tokens[][TOKEN_LEN], int count, char *output,
                         size_t cap) {
    (void)count;
    int64_t degrees = 0;
    if (!lex_int(tokens[3], &degrees)) return ST_TYPE;
    if (degrees != 0 && degrees != 90 && degrees != 180 && degrees != 270) {
        return ST_STATE;
    }
    jrn_record(engine->journal, image);
    if (degrees == 90 || degrees == 270) {
        int64_t old_width = image->width;
        image->width = image->height;
        image->height = old_width;
    }
    image->rotation = (image->rotation + degrees) % 360;
    return finish(image, "ROTATE", degrees, 0, output, cap);
}

static StatusCode tone(OperationEngine *engine, Image *image,
                       char tokens[][TOKEN_LEN], int count,
                       const char *operation, char *output, size_t cap) {
    (void)count;
    int64_t delta = 0;
    if (!lex_int(tokens[3], &delta)) return ST_TYPE;
    if (!dom_in_range(delta, -100, 100)) return ST_RANGE;
    jrn_record(engine->journal, image);
    if (strcmp(operation, "BRIGHT") == 0) {
        image->bright += delta;
        if (image->bright < -100) image->bright = -100;
        if (image->bright > 100) image->bright = 100;
    } else {
        image->contrast += delta;
        if (image->contrast < -100) image->contrast = -100;
        if (image->contrast > 100) image->contrast = 100;
    }
    return finish(image, operation, delta, 0, output, cap);
}

static StatusCode filter(OperationEngine *engine, Image *image,
                         char tokens[][TOKEN_LEN], int count, char *output,
                         size_t cap) {
    (void)count;
    char name[10];
    lex_upper(tokens[3], name, sizeof(name));
    if (!dom_valid_filter(name)) return ST_BAD_ARG;
    jrn_record(engine->journal, image);
    snprintf(image->filter_name, sizeof(image->filter_name), "%s", name);
    return finish(image, "FILTER", dom_filter_code(name), 0, output, cap);
}

static StatusCode text(OperationEngine *engine, Image *image,
                       char tokens[][TOKEN_LEN], int count, char *output,
                       size_t cap) {
    (void)count;
    int64_t x = 0;
    int64_t y = 0;
    int64_t length = 0;
    if (!lex_int(tokens[3], &x) || !lex_int(tokens[4], &y) ||
        !lex_int(tokens[5], &length)) return ST_TYPE;
    if (!dom_in_range(length, 1, 64)) return ST_RANGE;
    if (!dom_in_range(x, 0, image->width - 1) ||
        !dom_in_range(y, 0, image->height - 1)) return ST_STATE;
    if (image->texts >= MAX_TEXT) return ST_LIMIT;
    jrn_record(engine->journal, image);
    image->texts += 1;
    image->textlen += length;
    return finish(image, "TEXT", x, length, output, cap);
}

static StatusCode shape(OperationEngine *engine, Image *image,
                        char tokens[][TOKEN_LEN], int count, char *output,
                        size_t cap) {
    (void)count;
    char kind[10];
    int64_t size = 0;
    if (!lex_int(tokens[4], &size)) return ST_TYPE;
    lex_upper(tokens[3], kind, sizeof(kind));
    if (!dom_valid_shape(kind)) return ST_BAD_ARG;
    if (!dom_in_range(size, 1, 512)) return ST_RANGE;
    if (image->shapes >= MAX_SHAPES) return ST_LIMIT;
    jrn_record(engine->journal, image);
    image->shapes += 1;
    image->area += size * size;
    return finish(image, "SHAPE", size, size, output, cap);
}

StatusCode ops_create(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                      char *output, size_t cap) {
    if (count != 5) return ST_SYNTAX;
    if (!lex_id(tokens[1])) return ST_ID;
    int64_t width = 0;
    int64_t height = 0;
    int64_t bg = 0;
    if (!lex_int(tokens[2], &width) || !lex_int(tokens[3], &height) ||
        !lex_int(tokens[4], &bg)) return ST_TYPE;
    if (!dom_in_range(width, 1, MAX_DIM) || !dom_in_range(height, 1, MAX_DIM) ||
        !dom_in_range(bg, 0, 255)) return ST_RANGE;
    if (reg_find(engine->registry, tokens[1]) >= 0) return ST_EXISTS;
    Image image;
    dom_new_image(&image, tokens[1], width, height, bg);
    if (!reg_create(engine->registry, &image)) return ST_LIMIT;
    snprintf(output, cap, "OK NEW id=%s rev=0 w=%" PRId64 " h=%" PRId64
             " bg=%" PRId64, image.id, width, height, bg);
    return ST_OK;
}

StatusCode ops_edit(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                    char *output, size_t cap) {
    if (count < 4) return ST_SYNTAX;
    if (!lex_id(tokens[1])) return ST_ID;
    Image *image = reg_get(engine->registry, tokens[1]);
    if (image == NULL) return ST_NOT_FOUND;
    if (!image->active) return ST_STATE;
    char operation[16];
    lex_upper(tokens[2], operation, sizeof(operation));
    if (strcmp(operation, "CROP") == 0) {
        if (count != 5) return ST_SYNTAX;
        return crop(engine, image, tokens, count, output, cap);
    }
    if (strcmp(operation, "RESIZE") == 0) {
        if (count != 5) return ST_SYNTAX;
        return resize(engine, image, tokens, count, output, cap);
    }
    if (strcmp(operation, "ROTATE") == 0) {
        if (count != 4) return ST_SYNTAX;
        return rotate(engine, image, tokens, count, output, cap);
    }
    if (strcmp(operation, "BRIGHT") == 0) {
        if (count != 4) return ST_SYNTAX;
        return tone(engine, image, tokens, count, "BRIGHT", output, cap);
    }
    if (strcmp(operation, "CONTRAST") == 0) {
        if (count != 4) return ST_SYNTAX;
        return tone(engine, image, tokens, count, "CONTRAST", output, cap);
    }
    if (strcmp(operation, "FILTER") == 0) {
        if (count != 4) return ST_SYNTAX;
        return filter(engine, image, tokens, count, output, cap);
    }
    if (strcmp(operation, "TEXT") == 0) {
        if (count != 6) return ST_SYNTAX;
        return text(engine, image, tokens, count, output, cap);
    }
    if (strcmp(operation, "SHAPE") == 0) {
        if (count != 5) return ST_SYNTAX;
        return shape(engine, image, tokens, count, output, cap);
    }
    return ST_BAD_ARG;
}

StatusCode ops_remove(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                      char *output, size_t cap) {
    if (count != 2) return ST_SYNTAX;
    if (!lex_id(tokens[1])) return ST_ID;
    Image *image = reg_get(engine->registry, tokens[1]);
    if (image == NULL) return ST_NOT_FOUND;
    if (!image->active) return ST_STATE;
    jrn_record(engine->journal, image);
    image->active = false;
    snprintf(output, cap, "OK REMOVE id=%s rev=%" PRId64, image->id,
             image->revision);
    return ST_OK;
}

StatusCode ops_undo(OperationEngine *engine, char tokens[][TOKEN_LEN], int count,
                    char *output, size_t cap) {
    if (count != 2 && count != 3) return ST_SYNTAX;
    if (!lex_id(tokens[1])) return ST_ID;
    if (reg_find(engine->registry, tokens[1]) < 0) return ST_NOT_FOUND;
    int64_t steps = 1;
    if (count == 3 && !lex_int(tokens[2], &steps)) return ST_TYPE;
    if (!dom_in_range(steps, 1, 100)) return ST_RANGE;
    StatusCode status = jrn_rewind(engine->journal, engine->registry, tokens[1], steps);
    if (status != ST_OK) return status;
    const Image *image = reg_get_const(engine->registry, tokens[1]);
    snprintf(output, cap,
             "OK UNDO id=%s rev=%" PRId64 " steps=%" PRId64 " state=%s",
             image->id, image->revision, steps, dom_state_name(image));
    return ST_OK;
}

const char *ops_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_LIMIT: return "LIMIT";
        case ST_STATE: return "STATE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_TYPE: return "TYPE";
        case ST_RANGE: return "RANGE";
        case ST_ID: return "ID";
        case ST_EXISTS: return "EXISTS";
        default: return "SYNTAX";
    }
}
