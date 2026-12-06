#include "app.h"

#define QUIT_SIGNAL "\x01QUIT"
#define OUTPUT_CAP 32768

static void advance_output(int *used, int written) {
    if (written <= 0) {
        return;
    }
    *used += written;
    if (*used > OUTPUT_CAP - 1) {
        *used = OUTPUT_CAP - 1;
    }
}

static void upper_command(char *cmd) {
    for (size_t i = 0; cmd[i] != '\0'; i += 1) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = (char)(cmd[i] - 32);
        }
    }
}

const char *dispatch(State *state, History *history, int argc, char tokens[MAX_TOKENS][MAX_TOKEN_LEN]) {
    static char out[OUTPUT_CAP];
    char cmd[MAX_TOKEN_LEN];
    copy_text(cmd, MAX_TOKEN_LEN, tokens[0]);
    upper_command(cmd);
    int nargs = argc - 1;
    char (*args)[MAX_TOKEN_LEN] = tokens + 1;

    if (strcmp(cmd, "CREATE") == 0) {
        return cmd_create(state, history, nargs, args);
    }
    if (strcmp(cmd, "ADD") == 0) {
        return cmd_add(state, history, nargs, args);
    }
    if (strcmp(cmd, "EDIT") == 0) {
        return cmd_edit(state, history, nargs, args);
    }
    if (strcmp(cmd, "QUIZ") == 0) {
        return cmd_quiz(state, history, nargs, args);
    }
    if (strcmp(cmd, "REMOVE") == 0) {
        return cmd_remove(state, history, nargs, args);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        int depth = undo_history(history, state);
        if (depth < 0) {
            return "ERR EMPTY";
        }
        snprintf(out, sizeof(out), "UNDO %d", depth);
        return out;
    }
    if (strcmp(cmd, "PLAY") == 0) {
        if (nargs != 1 || !valid_id(args[0])) {
            return "ERR ARG";
        }
        Story *story = get_story(state, args[0]);
        if (story == NULL) {
            return "ERR NOENT";
        }
        snprintf(out, sizeof(out), "PLAY %s %d %d %d %d", story->id, readiness(story),
                 total_words(story), scene_count(story), quiz_points(story));
        return out;
    }
    if (strcmp(cmd, "RANK") == 0) {
        if (nargs != 1) {
            return "ERR ARG";
        }
        int limit = 0;
        if (!parse_int(args[0], 1, 10, &limit)) {
            return "ERR ARG";
        }
        RankRow rows[MAX_STORIES];
        int count = rank_stories(state, limit, rows);
        int used = snprintf(out, sizeof(out), "RANK %d", count);
        for (int i = 0; i < count; i += 1) {
            advance_output(&used, snprintf(out + used, (size_t)(OUTPUT_CAP - used),
                                           "\nR %s %d %d", rows[i].id, rows[i].score, rows[i].words));
        }
        advance_output(&used, snprintf(out + used, (size_t)(OUTPUT_CAP - used), "\nEND"));
        return out;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (nargs != 1 || !valid_id(args[0])) {
            return "ERR ARG";
        }
        Story *story = get_story(state, args[0]);
        if (story == NULL) {
            return "ERR NOENT";
        }
        return stats_line(story);
    }
    if (strcmp(cmd, "FIND") == 0) {
        if (nargs != 2 || !valid_theme(args[0])) {
            return "ERR ARG";
        }
        int floor = 0;
        if (!parse_int(args[1], 0, MAX_WORDS, &floor)) {
            return "ERR ARG";
        }
        int chunk = MAX_STORIES * MAX_STORY_SCENES;
        FindRow *rows = (FindRow *)malloc(sizeof(FindRow) * (size_t)chunk);
        if (rows == NULL) {
            return "ERR CMD";
        }
        int count = find_scenes(state, args[0], floor, rows, chunk);
        int used = snprintf(out, sizeof(out), "FIND %d", count);
        for (int i = 0; i < count; i += 1) {
            advance_output(&used, snprintf(out + used, (size_t)(OUTPUT_CAP - used),
                                           "\nF %s %s %d", rows[i].story, rows[i].scene, rows[i].words));
        }
        advance_output(&used, snprintf(out + used, (size_t)(OUTPUT_CAP - used), "\nEND"));
        free(rows);
        return out;
    }
    if (strcmp(cmd, "QUIT") == 0) {
        return QUIT_SIGNAL;
    }
    return "ERR CMD";
}

int main(void) {
    State state;
    state_init(&state);
    History history;
    history_init(&history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
        int argc = tokenize(line, tokens);
        if (argc == 0) {
            continue;
        }
        const char *output = dispatch(&state, &history, argc, tokens);
        if (strcmp(output, QUIT_SIGNAL) == 0) {
            break;
        }
        printf("%s\n", output);
    }
    history_free(&history);
    return 0;
}
