#include "app.h"

void stats_report(State *state, char *out) {
    int images = state->image_count;
    int filters = state->filter_count;
    long long pixels = 0;
    int index = 0;
    while (index < state->image_count) {
        pixels += (long long)state->images[index].w * state->images[index].h;
        index += 1;
    }
    long long avg_mean = 0;
    if (images > 0) {
        avg_mean = sum_of_means(state) / images;
    }
    sprintf(out, "OK STATS %d %d %lld %lld %lld %lld", images, filters, pixels,
            state->applies, state->undos, avg_mean);
}

void dispatch(State *state, char **tokens, int count, char *out) {
    char *command = tokens[0];
    if (strcmp(command, "IMAGE") == 0) {
        handle_image(state, tokens, count, out);
        return;
    }
    if (strcmp(command, "FILTER") == 0) {
        handle_filter(state, tokens, count, out);
        return;
    }
    if (strcmp(command, "APPLY") == 0) {
        handle_apply(state, tokens, count, out);
        return;
    }
    if (strcmp(command, "PREVIEW") == 0) {
        handle_preview(state, tokens, count, out);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        handle_query(state, tokens, count, out);
        return;
    }
    if (strcmp(command, "HIST") == 0) {
        handle_hist(state, tokens, count, out);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        handle_rank(state, tokens, count, out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            sprintf(out, "ERR SYNTAX");
            return;
        }
        HistoryEntry entry;
        if (!undo_last(state, &entry)) {
            sprintf(out, "ERR EMPTY_HISTORY");
            return;
        }
        sprintf(out, "OK UNDO %s %s", entry.kind, entry.id);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            sprintf(out, "ERR SYNTAX");
            return;
        }
        stats_report(state, out);
        return;
    }
    sprintf(out, "ERR UNKNOWN_CMD");
}

static void release_state(State *state) {
    int index = 0;
    while (index < state->image_count) {
        free(state->images[index].grid);
        state->images[index].grid = NULL;
        index += 1;
    }
    index = 0;
    while (index < state->history_count) {
        free(state->history[index].grid);
        state->history[index].grid = NULL;
        index += 1;
    }
    free(state->history);
    state->history = NULL;
}

int main(void) {
    State state;
    init_state(&state);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[12];
        int count = split_tokens(line, tokens, 12);
        if (count == 0) {
            continue;
        }
        if (is_quit(tokens, count)) {
            break;
        }
        char out[8192];
        out[0] = '\0';
        dispatch(&state, tokens, count, out);
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    release_state(&state);
    return 0;
}
