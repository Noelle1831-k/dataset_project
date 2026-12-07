#include "app.h"

static void handle_load(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    if (!arity(count, 5)) {
        snprintf(out, MAX_OUT, "ERR BAD_ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, MAX_OUT, "ERR BAD_ID");
        return;
    }
    if (store_find(state, tokens[1]) >= 0) {
        snprintf(out, MAX_OUT, "ERR DUP_IMAGE");
        return;
    }
    long long width = 0;
    long long height = 0;
    long long seed = 0;
    bool width_ok = parse_range(tokens[2], 1, MAX_DIM, &width);
    bool height_ok = parse_range(tokens[3], 1, MAX_DIM, &height);
    bool seed_ok = parse_range(tokens[4], 0, 255, &seed);
    if (!width_ok || !height_ok || !seed_ok) {
        snprintf(out, MAX_OUT, "ERR BAD_RANGE");
        return;
    }
    if (state->count >= MAX_IMAGES) {
        snprintf(out, MAX_OUT, "ERR LIMIT");
        return;
    }
    if (!store_add(state, tokens[1], (int)width, (int)height, (int)seed)) {
        snprintf(out, MAX_OUT, "ERR LIMIT");
        return;
    }
    Image *image = &state->items[store_find(state, tokens[1])];
    snprintf(out, MAX_OUT, "OK LOADED %s %d %d %d", image->ident, image->width, image->height, image->count);
}

static void handle_filter(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    if (!arity(count, 4)) {
        snprintf(out, MAX_OUT, "ERR BAD_ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, MAX_OUT, "ERR BAD_ID");
        return;
    }
    if (!parse_filter(tokens[2])) {
        snprintf(out, MAX_OUT, "ERR BAD_FILTER");
        return;
    }
    long long intensity = 0;
    if (!parse_range(tokens[3], 0, 100, &intensity)) {
        snprintf(out, MAX_OUT, "ERR BAD_RANGE");
        return;
    }
    int index = store_find(state, tokens[1]);
    if (index < 0) {
        snprintf(out, MAX_OUT, "ERR NO_IMAGE");
        return;
    }
    apply_filter(state, index, tokens[2], (int)intensity, out);
}

static void handle_undo(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    if (!arity(count, 2)) {
        snprintf(out, MAX_OUT, "ERR BAD_ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, MAX_OUT, "ERR BAD_ID");
        return;
    }
    int index = store_find(state, tokens[1]);
    if (index < 0) {
        snprintf(out, MAX_OUT, "ERR NO_IMAGE");
        return;
    }
    int remaining = 0;
    if (!undo_snapshot(state, index, &remaining)) {
        snprintf(out, MAX_OUT, "ERR EMPTY_HISTORY");
        return;
    }
    snprintf(out, MAX_OUT, "OK UNDO %s %d", state->items[index].ident, remaining);
}

static void handle_preview(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    if (!arity(count, 2)) {
        snprintf(out, MAX_OUT, "ERR BAD_ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, MAX_OUT, "ERR BAD_ID");
        return;
    }
    int index = store_find(state, tokens[1]);
    if (index < 0) {
        snprintf(out, MAX_OUT, "ERR NO_IMAGE");
        return;
    }
    preview_line(&state->items[index], out);
}

static void handle_hist(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    if (!arity(count, 3)) {
        snprintf(out, MAX_OUT, "ERR BAD_ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        snprintf(out, MAX_OUT, "ERR BAD_ID");
        return;
    }
    int index = store_find(state, tokens[1]);
    if (index < 0) {
        snprintf(out, MAX_OUT, "ERR NO_IMAGE");
        return;
    }
    long long bucket = 0;
    if (!parse_range(tokens[2], 0, BUCKETS - 1, &bucket)) {
        snprintf(out, MAX_OUT, "ERR BAD_RANGE");
        return;
    }
    Image *image = &state->items[index];
    int hits = histogram_count(image, (int)bucket);
    snprintf(out, MAX_OUT, "OK HIST %s %d %d %d", image->ident, (int)bucket, hits, image->count);
}

static int selector(char tokens[][MAX_TOKEN], int count, int index, char *name) {
    if (count <= index) {
        return 0;
    }
    if (strcmp(tokens[index], "-") == 0) {
        strcpy(name, "-");
        return 1;
    }
    if (!parse_filter(tokens[index])) {
        return 2;
    }
    strcpy(name, tokens[index]);
    return 1;
}

static void handle_list(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    if (count < 1 || count > 2) {
        snprintf(out, MAX_OUT, "ERR BAD_ARGS");
        return;
    }
    char name[MAX_TOKEN];
    name[0] = '\0';
    int mode = selector(tokens, count, 1, name);
    if (mode == 2) {
        snprintf(out, MAX_OUT, "ERR BAD_FILTER");
        return;
    }
    char ids[MAX_IMAGES][MAX_TOKEN];
    int picked = selected_ids(state, name, mode == 1, ids);
    list_line(ids, picked, out);
}

static void handle_rank(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    if (count < 2 || count > 3) {
        snprintf(out, MAX_OUT, "ERR BAD_ARGS");
        return;
    }
    long long limit = 0;
    if (!parse_range(tokens[1], 0, MAX_IMAGES, &limit)) {
        snprintf(out, MAX_OUT, "ERR BAD_RANGE");
        return;
    }
    char name[MAX_TOKEN];
    name[0] = '\0';
    int mode = selector(tokens, count, 2, name);
    if (mode == 2) {
        snprintf(out, MAX_OUT, "ERR BAD_FILTER");
        return;
    }
    char ids[MAX_IMAGES][MAX_TOKEN];
    int picked = selected_ids(state, name, mode == 1, ids);
    rank_line(state, ids, picked, (int)limit, out);
}

static bool dispatch(Store *state, char tokens[][MAX_TOKEN], int count, char *out) {
    const char *command = tokens[0];
    if (strcmp(command, "LOAD") == 0) {
        handle_load(state, tokens, count, out);
        return true;
    }
    if (strcmp(command, "FILTER") == 0) {
        handle_filter(state, tokens, count, out);
        return true;
    }
    if (strcmp(command, "UNDO") == 0) {
        handle_undo(state, tokens, count, out);
        return true;
    }
    if (strcmp(command, "PREVIEW") == 0) {
        handle_preview(state, tokens, count, out);
        return true;
    }
    if (strcmp(command, "HIST") == 0) {
        handle_hist(state, tokens, count, out);
        return true;
    }
    if (strcmp(command, "LIST") == 0) {
        handle_list(state, tokens, count, out);
        return true;
    }
    if (strcmp(command, "RANK") == 0) {
        handle_rank(state, tokens, count, out);
        return true;
    }
    if (strcmp(command, "QUIT") == 0) {
        return false;
    }
    snprintf(out, MAX_OUT, "ERR UNKNOWN_COMMAND");
    return true;
}

int main(void) {
    Store state;
    init_store(&state);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[8][MAX_TOKEN];
        int count = tokenize(line, tokens, 8);
        if (count == 0) {
            continue;
        }
        char out[MAX_OUT];
        out[0] = '\0';
        if (!dispatch(&state, tokens, count, out)) {
            break;
        }
        printf("%s\n", out);
    }
    store_free(&state);
    return 0;
}
