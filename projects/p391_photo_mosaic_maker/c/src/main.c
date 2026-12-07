#include "app.h"

void output_init(Output *out) {
    out->count = 0;
}

void output_add(Output *out, const char *format, ...) {
    if (out->count >= MAX_OUTPUT_LINES) {
        return;
    }
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(out->lines[out->count], OUTPUT_LINE_MAX, format, arguments);
    va_end(arguments);
    out->count += 1;
}

void dispatch(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    char command[TOKEN_MAX];
    upper_copy(tokens[0], command, TOKEN_MAX);
    if (strcmp(command, "CANVAS") == 0) {
        command_canvas(engine, tokens, count, out);
    } else if (strcmp(command, "TILE") == 0) {
        command_tile(engine, tokens, count, out);
    } else if (strcmp(command, "PLACE") == 0) {
        command_place(engine, tokens, count, out);
    } else if (strcmp(command, "ERASE") == 0) {
        command_erase(engine, tokens, count, out);
    } else if (strcmp(command, "UNDO") == 0) {
        command_undo(engine, tokens, count, out);
    } else if (strcmp(command, "RANK") == 0) {
        command_rank(engine, tokens, count, out);
    } else if (strcmp(command, "STATS") == 0) {
        command_stats(engine, tokens, count, out);
    } else {
        output_add(out, "ERR UNKNOWN_CMD");
    }
}

void run(void) {
    Engine engine;
    engine_init(&engine);
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *line = trim_text(buffer);
        if (*line == '\0' || *line == '#') {
            continue;
        }
        char upper[TOKEN_MAX];
        upper_copy(line, upper, TOKEN_MAX);
        if (strcmp(upper, "QUIT") == 0) {
            break;
        }
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        Output out;
        output_init(&out);
        dispatch(&engine, tokens, count, &out);
        for (int index = 0; index < out.count; index += 1) {
            puts(out.lines[index]);
        }
    }
    engine_free(&engine);
}

int main(void) {
    run();
    return 0;
}
