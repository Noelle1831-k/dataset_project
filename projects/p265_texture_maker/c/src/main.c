#include "app.h"

static void dispatch(Canvas *storage, int *has_canvas, History *history,
                     const char *command, char **args, int argc, char *out, int cap) {
    Canvas *canvas = *has_canvas ? storage : NULL;
    if (strcmp(command, "NEW") == 0) {
        if (do_new(storage, history, args, argc, out, cap)) {
            *has_canvas = 1;
        }
        return;
    }
    if (strcmp(command, "SET") == 0) {
        do_set(canvas, history, args, argc, out, cap);
        return;
    }
    if (strcmp(command, "RECT") == 0) {
        do_rect(canvas, history, args, argc, out, cap);
        return;
    }
    if (strcmp(command, "NOISE") == 0) {
        do_noise(canvas, history, args, argc, out, cap);
        return;
    }
    if (strcmp(command, "BLEND") == 0) {
        do_blend(canvas, history, args, argc, out, cap);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        int steps = 0;
        if (!int_arg(args, argc, 0, &steps)) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        if (steps < 0 || steps > 100000) {
            snprintf(out, (size_t)cap, "ERR RANGE");
            return;
        }
        if (canvas == NULL) {
            snprintf(out, (size_t)cap, "ERR NO_CANVAS");
            return;
        }
        snprintf(out, (size_t)cap, "OK UNDO %d", history_undo(history, canvas, steps));
        return;
    }
    if (strcmp(command, "STAT") == 0) {
        Region region;
        const char *err = NULL;
        if (!resolve_region(canvas, args, argc, &region, &err)) {
            snprintf(out, (size_t)cap, "%s", err);
            return;
        }
        region_report(canvas, &region, out, cap);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        int limit = 0;
        if (canvas == NULL) {
            snprintf(out, (size_t)cap, "ERR NO_CANVAS");
            return;
        }
        if (!int_arg(args, argc, 0, &limit)) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        if (limit < 1 || limit > MAX_RANK) {
            snprintf(out, (size_t)cap, "ERR RANGE");
            return;
        }
        rank_report(canvas, limit, out, cap);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        stats_report(canvas, out, cap);
        return;
    }
    snprintf(out, (size_t)cap, "ERR UNKNOWN");
}

int main(void) {
    Canvas storage;
    canvas_init(&storage);
    int has_canvas = 0;
    History history;
    history_init(&history);
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        char *tokens[MAX_TOKENS];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count <= 0) {
            continue;
        }
        char command[32];
        upper_copy(tokens[0], command, 32);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        char out[REPLY_CAP];
        out[0] = '\0';
        dispatch(&storage, &has_canvas, &history, command, tokens + 1, count - 1,
                 out, REPLY_CAP);
        printf("%s\n", out);
    }
    if (storage.grid != NULL) {
        canvas_destroy(&storage);
    }
    history_clear(&history);
    return 0;
}
