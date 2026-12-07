#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void handle_config(App *app, char *tokens[], int count) {
    if (count != 4) {
        print_error("ARGS");
        return;
    }
    int values[3] = {0, 0, 0};
    for (int index = 1; index <= 3; index += 1) {
        int code = bounded(tokens[index], 0, 300, &values[index - 1]);
        if (code == 1) {
            print_error("ARGS");
            return;
        }
        if (code == 2) {
            print_error("RANGE");
            return;
        }
    }
    int bpm = values[0];
    int swing = values[1];
    int grid = values[2];
    if (bpm < 40 || bpm > 300 || swing > 100 || grid < 1 || grid > 16) {
        print_error("RANGE");
        return;
    }
    change_config(app, bpm, swing, grid);
    printf("OK CONFIG bpm=%d swing=%d grid=%d\n", bpm, swing, grid);
}

static void handle_add(App *app, char *tokens[], int count) {
    if (count != 5) {
        print_error("ARGS");
        return;
    }
    if (!is_id(tokens[1])) {
        print_error("ID");
        return;
    }
    if (!is_sound(tokens[2])) {
        print_error("SOUND");
        return;
    }
    int step = 0;
    int velocity = 0;
    int code = bounded(tokens[3], 0, 63, &step);
    if (code == 1) {
        print_error("ARGS");
        return;
    }
    if (code == 2) {
        print_error("RANGE");
        return;
    }
    code = bounded(tokens[4], 1, 127, &velocity);
    if (code == 1) {
        print_error("ARGS");
        return;
    }
    if (code == 2) {
        print_error("RANGE");
        return;
    }
    const char *result = add_hit(app, tokens[1], tokens[2], step, velocity);
    if (result != NULL) {
        print_error(result);
        return;
    }
    printf("OK ADD %s\n", tokens[1]);
}

static void handle_set(App *app, char *tokens[], int count) {
    if (count != 4) {
        print_error("ARGS");
        return;
    }
    const char *id = tokens[1];
    const char *field = tokens[2];
    const char *raw = tokens[3];
    if (!is_id(id)) {
        print_error("ID");
        return;
    }
    if (!is_field(field)) {
        print_error("FIELD");
        return;
    }
    if (find_hit(app, id) == NULL) {
        print_error("NOTFOUND");
        return;
    }
    int number = 0;
    if (strcmp(field, "sound") == 0) {
        if (!is_sound(raw)) {
            print_error("SOUND");
            return;
        }
    } else {
        int high = strcmp(field, "step") == 0 ? 63 : 127;
        int code = bounded(raw, 0, high, &number);
        if (code == 1) {
            print_error("ARGS");
            return;
        }
        if (code == 2) {
            print_error("RANGE");
            return;
        }
        if (strcmp(field, "vel") == 0 && number < 1) {
            print_error("RANGE");
            return;
        }
    }
    const char *result = set_hit(app, id, field, raw, number);
    if (result != NULL) {
        print_error(result);
        return;
    }
    if (strcmp(field, "sound") == 0) {
        printf("OK SET %s %s %s\n", id, field, raw);
    } else {
        printf("OK SET %s %s %d\n", id, field, number);
    }
}

static void handle_del(App *app, char *tokens[], int count) {
    if (count != 2) {
        print_error("ARGS");
        return;
    }
    if (!is_id(tokens[1])) {
        print_error("ID");
        return;
    }
    const char *result = delete_hit(app, tokens[1]);
    if (result != NULL) {
        print_error(result);
        return;
    }
    printf("OK DEL %s\n", tokens[1]);
}

static const char *kind_name(int kind) {
    if (kind == KIND_ADD) {
        return "ADD";
    }
    if (kind == KIND_SET) {
        return "SET";
    }
    return "DEL";
}

static void handle_undo(App *app, char *tokens[], int count) {
    (void)tokens;
    if (count != 1) {
        print_error("ARGS");
        return;
    }
    UndoRec record;
    if (!undo_last(app, &record)) {
        print_error("EMPTY");
        return;
    }
    printf("OK UNDO %s %s\n", kind_name(record.kind), record.id);
}

static void handle_query(App *app, char *tokens[], int count) {
    if (count != 4) {
        print_error("ARGS");
        return;
    }
    const char *sound = tokens[1];
    if (strcmp(sound, "*") != 0 && !is_sound(sound)) {
        print_error("SOUND");
        return;
    }
    int low = 0;
    int high = 0;
    int code = bounded(tokens[2], 0, 63, &low);
    if (code == 1) {
        print_error("ARGS");
        return;
    }
    if (code == 2) {
        print_error("RANGE");
        return;
    }
    code = bounded(tokens[3], 0, 63, &high);
    if (code == 1) {
        print_error("ARGS");
        return;
    }
    if (code == 2) {
        print_error("RANGE");
        return;
    }
    if (low > high) {
        print_error("RANGE");
        return;
    }
    Hit hits[MAX_HITS];
    int found = query_hits(app, sound, low, high, hits);
    printf("Q %d\n", found);
    for (int index = 0; index < found; index += 1) {
        printf("H %s %s %d %d\n", hits[index].id, hits[index].sound,
               hits[index].step, hits[index].vel);
    }
}

static void handle_rank(App *app, char *tokens[], int count) {
    if (count != 2) {
        print_error("ARGS");
        return;
    }
    int limit = 0;
    int code = bounded(tokens[1], 1, 100, &limit);
    if (code == 1) {
        print_error("ARGS");
        return;
    }
    if (code == 2) {
        print_error("RANGE");
        return;
    }
    RankRow rows[100];
    int found = top_ranked(app, limit, rows);
    printf("K %d\n", found);
    for (int index = 0; index < found; index += 1) {
        printf("R %d %s %d\n", rows[index].rank, rows[index].id,
               rows[index].score);
    }
}

static void handle_stats(App *app, char *tokens[], int count) {
    (void)tokens;
    if (count != 1) {
        print_error("ARGS");
        return;
    }
    Stats stats = compute_stats(app);
    char output[256];
    format_stats(&stats, output, sizeof(output));
    printf("%s\n", output);
}

static void dispatch(App *app, char *tokens[], int count) {
    const char *command = tokens[0];
    if (strcmp(command, "CONFIG") == 0) {
        handle_config(app, tokens, count);
    } else if (strcmp(command, "ADD") == 0) {
        handle_add(app, tokens, count);
    } else if (strcmp(command, "SET") == 0) {
        handle_set(app, tokens, count);
    } else if (strcmp(command, "DEL") == 0) {
        handle_del(app, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(app, tokens, count);
    } else if (strcmp(command, "QUERY") == 0) {
        handle_query(app, tokens, count);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(app, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(app, tokens, count);
    } else {
        print_error("CMD");
    }
}

int main(void) {
    App app = make_app();
    char line[8192];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&app, tokens, count);
    }
    return 0;
}
