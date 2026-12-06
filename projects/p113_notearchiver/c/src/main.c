#include "app.h"

static void reject(const char *code) {
    printf("ERR %s\n", code);
}

static void handle_add(char tokens[MAX_TOKENS][TOKEN_LEN], App *app) {
    int note_id = 0;
    int score = 0;
    if (!parse_id(tokens[1], &note_id) || !parse_uint(tokens[3], &score)) {
        reject("INT");
        return;
    }
    if (!valid_name(tokens[2]) || !valid_name(tokens[4])) {
        reject("NAME");
        return;
    }
    if (!score_in_range(score)) {
        reject("RANGE");
        return;
    }
    const char *error = mutate_add(app, note_id, tokens[2], score, tokens[4]);
    if (error != NULL) {
        reject(error);
    } else {
        printf("OK ADD %d\n", note_id);
    }
}

static void handle_state_change(char tokens[MAX_TOKENS][TOKEN_LEN], App *app,
                                int archived) {
    const char *command = archived ? "ARCH" : "REST";
    int note_id = 0;
    if (!parse_id(tokens[1], &note_id)) {
        reject("INT");
        return;
    }
    const char *error = archived ? mutate_archive(app, note_id)
                                 : mutate_restore(app, note_id);
    if (error != NULL) {
        reject(error);
    } else {
        printf("OK %s %d\n", command, note_id);
    }
}

static void handle_tag(char tokens[MAX_TOKENS][TOKEN_LEN], App *app) {
    int note_id = 0;
    if (!parse_id(tokens[1], &note_id)) {
        reject("INT");
        return;
    }
    if (!valid_name(tokens[2])) {
        reject("NAME");
        return;
    }
    const char *error = mutate_tag(app, note_id, tokens[2]);
    if (error != NULL) {
        reject(error);
    } else {
        printf("OK TAG %d %s\n", note_id, tokens[2]);
    }
}

static void handle_search(char tokens[MAX_TOKENS][TOKEN_LEN], App *app) {
    if (!valid_name(tokens[1])) {
        reject("NAME");
        return;
    }
    int minimum = 0;
    if (!parse_uint(tokens[2], &minimum)) {
        reject("INT");
        return;
    }
    if (!score_in_range(minimum)) {
        reject("RANGE");
        return;
    }
    Note *matches[MAX_NOTES];
    int count = search_archived(&app->state, tokens[1], minimum, matches,
                                MAX_NOTES);
    rank_matches(matches, count);
    printf("OK %d\n", count);
    for (int index = 0; index < count; index += 1) {
        Note *note = matches[index];
        printf("N %d %d %s\n", note->id, note->score, note->notebook);
    }
}

static void handle_stats(char tokens[MAX_TOKENS][TOKEN_LEN], App *app) {
    if (!valid_name(tokens[1])) {
        reject("NAME");
        return;
    }
    Stats stats = compute_stats(&app->state, tokens[1]);
    char output[256];
    format_stats(&stats, output, sizeof(output));
    printf("%s\n", output);
}

static void handle_undo(App *app) {
    if (!undo_last(app)) {
        reject("EMPTY_HISTORY");
    } else {
        printf("OK UNDO\n");
    }
}

void dispatch(char tokens[MAX_TOKENS][TOKEN_LEN], int count, App *app) {
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        if (count != 5) {
            reject("ARGS");
        } else {
            handle_add(tokens, app);
        }
    } else if (strcmp(command, "ARCH") == 0 || strcmp(command, "REST") == 0) {
        if (count != 2) {
            reject("ARGS");
        } else {
            handle_state_change(tokens, app, strcmp(command, "ARCH") == 0);
        }
    } else if (strcmp(command, "TAG") == 0) {
        if (count != 3) {
            reject("ARGS");
        } else {
            handle_tag(tokens, app);
        }
    } else if (strcmp(command, "SEARCH") == 0) {
        if (count != 3) {
            reject("ARGS");
        } else {
            handle_search(tokens, app);
        }
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 2) {
            reject("ARGS");
        } else {
            handle_stats(tokens, app);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            reject("ARGS");
        } else {
            handle_undo(app);
        }
    } else {
        reject("CMD");
    }
}

int main(void) {
    App app;
    app_init(&app);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize_line(line, tokens);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            reject("ARGS");
            continue;
        }
        dispatch(tokens, count, &app);
    }
    return 0;
}
