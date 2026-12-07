#include "app.h"

#include <ctype.h>

static void uppercase_command(char *token) {
    int index = 0;
    while (token[index] != '\0') {
        token[index] = (char)toupper((unsigned char)token[index]);
        index++;
    }
}

static void dispatch(Store *store, History *history, char *tokens[], int count) {
    char command[64];
    if (count == 0) {
        return;
    }
    int copy = 0;
    while (tokens[0][copy] != '\0' && copy < 63) {
        command[copy] = tokens[0][copy];
        copy++;
    }
    command[copy] = '\0';
    uppercase_command(command);
    if (strcmp(command, "QUIT") == 0) {
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        const char *error = apply_add(store, history, tokens, count);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        Frame *frame = store_find(store, tokens[1]);
        if (frame == NULL) {
            printf("ERR NO_ID\n");
            return;
        }
        printf("OK ADD %s %d %d %d %d %d\n", frame->fid, frame->x, frame->y,
               frame->w, frame->h, frame->lum);
        return;
    }
    if (strcmp(command, "MOVE") == 0) {
        const char *error = apply_move(store, history, tokens, count);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        Frame *frame = store_find(store, tokens[1]);
        if (frame != NULL) {
            printf("OK MOVE %s %d %d\n", frame->fid, frame->x, frame->y);
        }
        return;
    }
    if (strcmp(command, "EXPOSE") == 0) {
        const char *error = apply_expose(store, history, tokens, count);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        Frame *frame = store_find(store, tokens[1]);
        if (frame != NULL) {
            printf("OK EXPOSE %s %d\n", frame->fid, frame->lum);
        }
        return;
    }
    if (strcmp(command, "ALIGN") == 0) {
        if (!count_args(count, 2)) {
            printf("ERR SYNTAX\n");
            return;
        }
        int tolerance = 0;
        if (!parse_bounded(tokens[1], 0, COORD_LIMIT, &tolerance)) {
            printf("ERR ARG\n");
            return;
        }
        AlignResult result = align_frames(store, history, tolerance);
        printf("OK ALIGN %d %d %d %d\n", result.shifted, result.total_shift,
               result.seams, result.span);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        Region region;
        const char *error = NULL;
        if (!parse_region(tokens, count, &region, &error)) {
            printf("ERR %s\n", error);
            return;
        }
        IdList result;
        range_scan(store, &region, &result);
        char line[8192];
        ids_line(line, "OK QUERY", &result);
        printf("%s\n", line);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        if (!count_args(count, 2)) {
            printf("ERR SYNTAX\n");
            return;
        }
        int limit = 0;
        if (!parse_bounded(tokens[1], 1, CAPACITY, &limit)) {
            printf("ERR ARG\n");
            return;
        }
        IdList result;
        rank_ids(store, limit, &result);
        char line[8192];
        ids_line(line, "OK RANK", &result);
        printf("%s\n", line);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (!count_args(count, 1)) {
            printf("ERR SYNTAX\n");
            return;
        }
        Stats stats = compute_stats(store);
        char line[256];
        stats_line(line, &stats);
        printf("%s\n", line);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!count_args(count, 1)) {
            printf("ERR SYNTAX\n");
            return;
        }
        int replayed = history_undo(history, store);
        if (replayed < 0) {
            printf("ERR EMPTY_HISTORY\n");
        } else {
            printf("OK UNDO %d\n", replayed);
        }
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store store;
    store.count = 0;
    History history;
    history_init(&history);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = split_tokens(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        char command[64];
        int index = 0;
        while (tokens[0][index] != '\0' && index < 63) {
            command[index] = tokens[0][index];
            index++;
        }
        command[index] = '\0';
        uppercase_command(command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    history_free(&history);
    return 0;
}
