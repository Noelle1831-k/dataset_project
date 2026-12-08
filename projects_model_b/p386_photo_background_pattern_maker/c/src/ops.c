#include "common.h"

static void ops_push(Result *result, const char *line) {
    if (result->count >= RESULT_MAX_LINES) {
        return;
    }
    strcpy(result->lines[result->count], line);
    result->count += 1;
}

static void ops_fail(Result *result, const char *code) {
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "ERR %s", code);
    ops_push(result, line);
}

static const char *ops_code(StatusCode status) {
    if (status == ST_BAD_INT) {
        return "BAD_INT";
    }
    return "RANGE";
}

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

static void ops_create(Engine *engine, const Tokens *tokens, Result *result) {
    if (tokens->count != 5) {
        ops_fail(result, "SYNTAX");
        return;
    }
    char ident[DOM_MAX_ID + 1];
    if (!lex_decode_id(tokens->token[1], ident)) {
        ops_fail(result, "BAD_ID");
        return;
    }
    int width = 0;
    int height = 0;
    int tone = 0;
    StatusCode status = lex_parse_int(tokens->token[2], 1, 4096, &width);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    status = lex_parse_int(tokens->token[3], 1, 4096, &height);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    status = lex_parse_int(tokens->token[4], 0, 255, &tone);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    if (reg_get(&engine->registry, ident) != NULL) {
        ops_fail(result, "DUP_ID");
        return;
    }
    Canvas canvas;
    dom_init_canvas(&canvas, ident, width, height, tone);
    jrn_record(&engine->journal, &engine->registry);
    if (!reg_add(&engine->registry, &canvas)) {
        ops_fail(result, "INTERNAL");
        return;
    }
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK CREATED %s", ident);
    ops_push(result, line);
}

static void ops_pattern(Engine *engine, const Tokens *tokens, Result *result) {
    if (tokens->count != 6) {
        ops_fail(result, "SYNTAX");
        return;
    }
    char ident[DOM_MAX_ID + 1];
    if (!lex_decode_id(tokens->token[1], ident)) {
        ops_fail(result, "BAD_ID");
        return;
    }
    Canvas *canvas = reg_get(&engine->registry, ident);
    if (canvas == NULL) {
        ops_fail(result, "NOT_FOUND");
        return;
    }
    char style[DOM_MAX_STYLE];
    if (!lex_decode_style(tokens->token[2], style)) {
        ops_fail(result, "BAD_STYLE");
        return;
    }
    int scale = 0;
    int opacity = 0;
    StatusCode status = lex_parse_int(tokens->token[3], 1, 16, &scale);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    status = lex_parse_int(tokens->token[4], 0, 100, &opacity);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    char color[DOM_MAX_COLOR + 1];
    if (!lex_decode_color(tokens->token[5], color)) {
        ops_fail(result, "BAD_COLOR");
        return;
    }
    jrn_record(&engine->journal, &engine->registry);
    snprintf(canvas->pattern.style, DOM_MAX_STYLE, "%s", style);
    canvas->pattern.scale = scale;
    canvas->pattern.opacity = opacity;
    snprintf(canvas->pattern.color, DOM_MAX_COLOR + 1, "%s", color);
    canvas->has_pattern = true;
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK PATTERN %s", ident);
    ops_push(result, line);
}

static void ops_shape(Engine *engine, const Tokens *tokens, Result *result) {
    if (tokens->count != 6) {
        ops_fail(result, "SYNTAX");
        return;
    }
    char ident[DOM_MAX_ID + 1];
    if (!lex_decode_id(tokens->token[1], ident)) {
        ops_fail(result, "BAD_ID");
        return;
    }
    Canvas *canvas = reg_get(&engine->registry, ident);
    if (canvas == NULL) {
        ops_fail(result, "NOT_FOUND");
        return;
    }
    char kind[DOM_MAX_KIND];
    if (!lex_decode_shape(tokens->token[2], kind)) {
        ops_fail(result, "BAD_SHAPE");
        return;
    }
    int x = 0;
    int y = 0;
    int size = 0;
    StatusCode status = lex_parse_int(tokens->token[3], 0, canvas->width - 1, &x);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    status = lex_parse_int(tokens->token[4], 0, canvas->height - 1, &y);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    status = lex_parse_int(tokens->token[5], 1, 64, &size);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    if (canvas->shape_count >= DOM_MAX_SHAPES) {
        ops_fail(result, "LIMIT");
        return;
    }
    jrn_record(&engine->journal, &engine->registry);
    Shape *shape = &canvas->shapes[canvas->shape_count];
    snprintf(shape->kind, DOM_MAX_KIND, "%s", kind);
    shape->x = x;
    shape->y = y;
    shape->size = size;
    canvas->shape_count += 1;
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK SHAPE %s %d", ident, canvas->shape_count);
    ops_push(result, line);
}

static void ops_filter(Engine *engine, const Tokens *tokens, Result *result) {
    if (tokens->count != 3) {
        ops_fail(result, "SYNTAX");
        return;
    }
    int low = 0;
    int high = 0;
    StatusCode status = lex_parse_int(tokens->token[1], 0, 255, &low);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    status = lex_parse_int(tokens->token[2], 0, 255, &high);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    if (low > high) {
        ops_fail(result, "RANGE");
        return;
    }
    int count = reg_count(&engine->registry);
    int slots = count > 0 ? count : 1;
    const Canvas **matches = (const Canvas **)malloc(
        (size_t)slots * sizeof(const Canvas *));
    if (matches == NULL) {
        ops_fail(result, "INTERNAL");
        return;
    }
    int found = srch_filter(&engine->registry, low, high, matches, count);
    met_format_filter(result, matches, found);
    free(matches);
}

static void ops_inspect(Engine *engine, const Tokens *tokens, Result *result) {
    if (tokens->count != 2) {
        ops_fail(result, "SYNTAX");
        return;
    }
    char ident[DOM_MAX_ID + 1];
    if (!lex_decode_id(tokens->token[1], ident)) {
        ops_fail(result, "BAD_ID");
        return;
    }
    const Canvas *canvas = reg_get_const(&engine->registry, ident);
    if (canvas == NULL) {
        ops_fail(result, "NOT_FOUND");
        return;
    }
    met_format_inspect(result, canvas);
}

static void ops_rollback(Engine *engine, const Tokens *tokens, Result *result) {
    if (tokens->count != 2) {
        ops_fail(result, "SYNTAX");
        return;
    }
    int steps = 0;
    StatusCode status = lex_parse_int(tokens->token[1], 1, 100000, &steps);
    if (status != ST_OK) {
        ops_fail(result, ops_code(status));
        return;
    }
    if (jrn_depth(&engine->journal) == 0) {
        ops_fail(result, "NO_HISTORY");
        return;
    }
    int applied = jrn_rollback(&engine->journal, &engine->registry, steps);
    char line[RESULT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK ROLLBACK %d", applied);
    ops_push(result, line);
}

static void ops_report(Engine *engine, const Tokens *tokens, Result *result) {
    if (tokens->count != 1) {
        ops_fail(result, "SYNTAX");
        return;
    }
    met_format_report(result, &engine->registry);
}

void ops_handle(Engine *engine, const Tokens *tokens, Result *result) {
    result->count = 0;
    result->stop = false;
    if (tokens->count == 0) {
        return;
    }
    const char *name = tokens->token[0];
    if (strcmp(name, "CREATE") == 0) {
        ops_create(engine, tokens, result);
    } else if (strcmp(name, "PATTERN") == 0) {
        ops_pattern(engine, tokens, result);
    } else if (strcmp(name, "SHAPE") == 0) {
        ops_shape(engine, tokens, result);
    } else if (strcmp(name, "FILTER") == 0) {
        ops_filter(engine, tokens, result);
    } else if (strcmp(name, "INSPECT") == 0) {
        ops_inspect(engine, tokens, result);
    } else if (strcmp(name, "ROLLBACK") == 0) {
        ops_rollback(engine, tokens, result);
    } else if (strcmp(name, "REPORT") == 0) {
        ops_report(engine, tokens, result);
    } else if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) {
        if (tokens->count != 1) {
            ops_fail(result, "SYNTAX");
            return;
        }
        result->stop = true;
    } else {
        ops_fail(result, "SYNTAX");
    }
}
