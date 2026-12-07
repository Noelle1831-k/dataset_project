#include "app.h"

#define FIELD_LIMIT 100000000
#define TOKEN_LIMIT 64

static int read_number(const char *token, int *out) {
    return parse_int(token, -FIELD_LIMIT, FIELD_LIMIT, out);
}

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void emit_result(const char *error) {
    if (error != NULL) {
        emit_error(error);
    }
}

static void layer_command(Doodle *doodle, char *args[], int argc) {
    if (argc < 2) {
        emit_error("ARGS");
        return;
    }
    const char *action = args[0];
    if (strcmp(action, "ADD") == 0) {
        if (argc != 3) {
            emit_error("ARGS");
            return;
        }
        int layer_id = 0;
        if (!read_number(args[1], &layer_id)) {
            emit_error("INT");
            return;
        }
        if (layer_id < 1 || layer_id > 1000000) {
            emit_error("RANGE");
            return;
        }
        emit_result(add_layer(doodle, layer_id, args[2]));
        return;
    }
    if (strcmp(action, "MOVE") == 0 || strcmp(action, "DROP") == 0) {
        int expected = strcmp(action, "MOVE") == 0 ? 3 : 2;
        if (argc != expected) {
            emit_error("ARGS");
            return;
        }
        int layer_id = 0;
        if (!read_number(args[1], &layer_id)) {
            emit_error("INT");
            return;
        }
        if (strcmp(action, "MOVE") == 0) {
            int position = 0;
            if (!read_number(args[2], &position)) {
                emit_error("INT");
                return;
            }
            emit_result(move_layer(doodle, layer_id, position));
        } else {
            emit_result(drop_layer(doodle, layer_id));
        }
        return;
    }
    emit_error("CMD");
}

static void draw_command(Doodle *doodle, char *args[], int argc) {
    if (argc != 9) {
        emit_error("ARGS");
        return;
    }
    int values[8];
    int index = 0;
    while (index < 8) {
        if (!read_number(args[index], &values[index])) {
            emit_error("INT");
            return;
        }
        index += 1;
    }
    int stroke_id = values[0];
    int layer_id = values[1];
    int x1 = values[2];
    int y1 = values[3];
    int x2 = values[4];
    int y2 = values[5];
    int width = values[6];
    int opacity = values[7];
    int color = 0;
    if (!parse_color(args[8], &color)) {
        emit_error("COLOR");
        return;
    }
    if (width < 1 || width > 64 || opacity < 0 || opacity > 10000) {
        emit_error("RANGE");
        return;
    }
    emit_result(draw_stroke(doodle, stroke_id, layer_id, x1, y1, x2, y2,
                            width, opacity, color));
}

static void query_command(Doodle *doodle, char *args[], int argc) {
    if (argc == 0) {
        emit_error("ARGS");
        return;
    }
    const char *kind = args[0];
    if (strcmp(kind, "LIST") == 0 && argc == 1) {
        list_view(doodle);
        return;
    }
    if (strcmp(kind, "STATS") == 0 && argc == 1) {
        stats_view(doodle);
        return;
    }
    if (strcmp(kind, "GET") == 0 || strcmp(kind, "LAYER") == 0 ||
        strcmp(kind, "TOP") == 0 || strcmp(kind, "HIST") == 0) {
        if (argc != 2) {
            emit_error("ARGS");
            return;
        }
        int value = 0;
        if (!read_number(args[1], &value)) {
            emit_error("INT");
            return;
        }
        if (strcmp(kind, "GET") == 0) {
            get_stroke(doodle, value);
            return;
        }
        if (strcmp(kind, "LAYER") == 0) {
            layer_view(doodle, value);
            return;
        }
        if (strcmp(kind, "TOP") == 0) {
            if (value < 1 || value > 1000) {
                emit_error("RANGE");
                return;
            }
            rank_view(doodle, value);
            return;
        }
        if (value < 1 || value > 32) {
            emit_error("RANGE");
            return;
        }
        histogram_view(doodle, value);
        return;
    }
    emit_error("CMD");
}

static Doodle *dispatch(Doodle *doodle, char *args[], int argc) {
    if (argc == 0) {
        return doodle;
    }
    const char *command = args[0];
    char *remaining[TOKEN_LIMIT];
    int count = argc - 1;
    int index = 0;
    while (index < count) {
        remaining[index] = args[index + 1];
        index += 1;
    }
    if (strcmp(command, "SETUP") == 0) {
        if (count != 2) {
            emit_error("ARGS");
            return doodle;
        }
        int width = 0;
        int height = 0;
        if (!read_number(remaining[0], &width) ||
            !read_number(remaining[1], &height)) {
            emit_error("INT");
            return doodle;
        }
        if (width < 1 || width > 10000 || height < 1 || height > 10000) {
            emit_error("RANGE");
            return doodle;
        }
        Doodle *fresh = doodle_new(width, height);
        if (fresh == NULL) {
            emit_error("RANGE");
            return doodle;
        }
        doodle_free(doodle);
        return fresh;
    }
    if (strcmp(command, "LAYER") == 0) {
        layer_command(doodle, remaining, count);
        return doodle;
    }
    if (strcmp(command, "DRAW") == 0) {
        draw_command(doodle, remaining, count);
        return doodle;
    }
    if (strcmp(command, "ERASE") == 0) {
        if (count != 1) {
            emit_error("ARGS");
            return doodle;
        }
        int stroke_id = 0;
        if (!read_number(remaining[0], &stroke_id)) {
            emit_error("INT");
            return doodle;
        }
        emit_result(erase_stroke(doodle, stroke_id));
        return doodle;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 0) {
            emit_error("ARGS");
            return doodle;
        }
        emit_result(undo(doodle));
        return doodle;
    }
    if (strcmp(command, "QUERY") == 0) {
        query_command(doodle, remaining, count);
        return doodle;
    }
    emit_error("CMD");
    return doodle;
}

int main(void) {
    Doodle *doodle = doodle_new(0, 0);
    if (doodle == NULL) {
        return 1;
    }
    char line[4096];
    char *parts[TOKEN_LIMIT];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, parts, TOKEN_LIMIT);
        if (count == 0) {
            continue;
        }
        if (strcmp(parts[0], "QUIT") == 0) {
            break;
        }
        doodle = dispatch(doodle, parts, count);
    }
    doodle_free(doodle);
    return 0;
}
