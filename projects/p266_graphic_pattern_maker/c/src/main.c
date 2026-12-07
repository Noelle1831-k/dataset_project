#include "app.h"

typedef struct {
    Canvas *canvas;
    PatternLibrary library;
    History history;
} Engine;

static void engine_init(Engine *engine) {
    engine->canvas = NULL;
    library_init(&engine->library);
    history_init(&engine->history);
}

static void engine_free(Engine *engine) {
    if (engine->canvas != NULL) {
        canvas_free(engine->canvas);
        engine->canvas = NULL;
    }
}

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void cmd_init(Engine *engine, char **tokens, int count) {
    if (count != 3) {
        emit_error("ARGS");
        return;
    }
    long long width = 0;
    long long height = 0;
    if (!parse_uint(tokens[1], &width) || !parse_uint(tokens[2], &height)) {
        emit_error("ARGS");
        return;
    }
    Canvas *next = canvas_new((int)width, (int)height);
    if (next == NULL) {
        emit_error("INIT");
        return;
    }
    if (engine->canvas != NULL) {
        canvas_free(engine->canvas);
    }
    engine->canvas = next;
    history_clear(&engine->history);
    printf("OK\n");
}

static void cmd_def(Engine *engine, char **tokens, int count) {
    if (count != 5) {
        emit_error("ARGS");
        return;
    }
    long long width = 0;
    long long height = 0;
    if (!parse_uint(tokens[2], &width) || !parse_uint(tokens[3], &height)) {
        emit_error("ARGS");
        return;
    }
    if (!valid_pattern_dims(width, height)) {
        emit_error("DEF");
        return;
    }
    int total = (int)(width * height);
    int cells[MAX_PATTERN_SIDE * MAX_PATTERN_SIDE];
    if (!parse_cells(tokens[4], total, cells)) {
        emit_error("DEF");
        return;
    }
    Pattern pattern;
    memset(&pattern, 0, sizeof(pattern));
    if (!pattern_build(&pattern, tokens[1], (int)width, (int)height, cells)) {
        emit_error("DEF");
        return;
    }
    if (!library_add(&engine->library, &pattern)) {
        free(pattern.cells);
        emit_error("DEF");
        return;
    }
    printf("OK\n");
}

static void cmd_apply(Engine *engine, char **tokens, int count) {
    if (count != 7) {
        emit_error("ARGS");
        return;
    }
    long long nums[5];
    for (int i = 0; i < 5; i += 1) {
        if (!parse_int(tokens[i + 2], &nums[i])) {
            emit_error("ARGS");
            return;
        }
    }
    const char *err = NULL;
    if (!apply_pattern(engine->canvas, &engine->library, &engine->history,
                       tokens[1], nums[0], nums[1], nums[2], nums[3], nums[4], &err)) {
        emit_error(err == NULL ? "VALUE" : err);
        return;
    }
    printf("OK\n");
}

static void cmd_fill(Engine *engine, char **tokens, int count) {
    if (count != 6) {
        emit_error("ARGS");
        return;
    }
    long long nums[5];
    for (int i = 0; i < 5; i += 1) {
        if (!parse_int(tokens[i + 1], &nums[i])) {
            emit_error("ARGS");
            return;
        }
    }
    const char *err = NULL;
    if (!fill_rect(engine->canvas, &engine->history, nums[0], nums[1],
                   nums[2], nums[3], nums[4], &err)) {
        emit_error(err == NULL ? "VALUE" : err);
        return;
    }
    printf("OK\n");
}

static void cmd_undo(Engine *engine, char **tokens, int count) {
    if (count != 2) {
        emit_error("ARGS");
        return;
    }
    long long steps = 0;
    if (!parse_int(tokens[1], &steps)) {
        emit_error("ARGS");
        return;
    }
    const char *err = NULL;
    if (!history_undo(&engine->history, engine->canvas, steps, &err)) {
        emit_error(err == NULL ? "UNDO" : err);
        return;
    }
    printf("OK\n");
}

static void cmd_pix(Engine *engine, char **tokens, int count) {
    if (count != 3) {
        emit_error("ARGS");
        return;
    }
    long long x = 0;
    long long y = 0;
    if (!parse_int(tokens[1], &x) || !parse_int(tokens[2], &y)) {
        emit_error("ARGS");
        return;
    }
    if (engine->canvas == NULL) {
        emit_error("NOINIT");
        return;
    }
    int value = 0;
    if (!pixel_value(engine->canvas, x, y, &value)) {
        emit_error("BOUNDS");
        return;
    }
    printf("%d\n", value);
}

static void dispatch(Engine *engine, char **tokens, int count) {
    const char *name = tokens[0];
    if (strcmp(name, "INIT") == 0) {
        cmd_init(engine, tokens, count);
        return;
    }
    if (strcmp(name, "DEF") == 0) {
        cmd_def(engine, tokens, count);
        return;
    }
    if (strcmp(name, "APPLY") == 0) {
        cmd_apply(engine, tokens, count);
        return;
    }
    if (strcmp(name, "FILL") == 0) {
        cmd_fill(engine, tokens, count);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        cmd_undo(engine, tokens, count);
        return;
    }
    if (strcmp(name, "PIX") == 0) {
        cmd_pix(engine, tokens, count);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        if (count != 1) {
            emit_error("ARGS");
            return;
        }
        stats_print(engine->canvas);
        return;
    }
    emit_error("CMD");
}

int main(void) {
    Engine engine;
    engine_init(&engine);
    char line[4096];
    char *tokens[MAX_TOKENS];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        dispatch(&engine, tokens, count);
    }
    engine_free(&engine);
    return 0;
}
