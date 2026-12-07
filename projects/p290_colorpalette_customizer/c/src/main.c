#include "app.h"

void dispatch(Store *store, char *tokens[], int count, char *out, size_t cap, int *quit) {
    char *command;
    *quit = 0;
    if (count <= 0) {
        out[0] = '\0';
        return;
    }
    uppercase(tokens[0]);
    command = tokens[0];
    if (strcmp(command, "QUIT") == 0) {
        if (count == 1) {
            *quit = 1;
            out[0] = '\0';
        } else {
            snprintf(out, cap, "ERR ARGS");
        }
        return;
    }
    if (strcmp(command, "PAL") == 0) {
        if (count != 3) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        palette_create(store, tokens[1], tokens[2], out, cap);
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        if (count != 3) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        swatch_add(store, tokens[1], tokens[2], out, cap);
        return;
    }
    if (strcmp(command, "ADJUST") == 0) {
        if (count != 6) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        swatch_adjust(store, tokens[1], tokens[2], tokens[3], tokens[4], tokens[5], out, cap);
        return;
    }
    if (strcmp(command, "MIX") == 0) {
        if (count != 5) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        swatch_mix(store, tokens[1], tokens[2], tokens[3], tokens[4], out, cap);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        int index;
        int total = 0;
        if (count != 1) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        if (!history_restore(store)) {
            snprintf(out, cap, "ERR EMPTY");
            return;
        }
        for (index = 0; index < store->count; index += 1) {
            total += store->palettes[index].count;
        }
        snprintf(out, cap, "OK UNDO %d", total);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        Palette *palette;
        long requested;
        long low_value = 0;
        long high_value = 255;
        if (count != 3 && count != 5) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        palette = find_palette(store, tokens[1]);
        if (palette == NULL) {
            snprintf(out, cap, "ERR NOTFOUND");
            return;
        }
        if (!parse_int(tokens[2], &requested)) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (!in_range(requested, 0, 64)) {
            snprintf(out, cap, "ERR RANGE");
            return;
        }
        if (count == 5) {
            if (!parse_int(tokens[3], &low_value) || !parse_int(tokens[4], &high_value)) {
                snprintf(out, cap, "ERR SYNTAX");
                return;
            }
            if (!in_range(low_value, 0, 255) || !in_range(high_value, 0, 255)) {
                snprintf(out, cap, "ERR RANGE");
                return;
            }
            if (low_value > high_value) {
                snprintf(out, cap, "ERR RANGE");
                return;
            }
        }
        rank_text(palette, (int)requested, (int)low_value, (int)high_value, out, cap);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        Palette *palette;
        if (count != 2) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        palette = find_palette(store, tokens[1]);
        if (palette == NULL) {
            snprintf(out, cap, "ERR NOTFOUND");
            return;
        }
        stats_text(palette, out, cap);
        return;
    }
    snprintf(out, cap, "ERR UNKNOWN");
}

int main(void) {
    static Store store;
    char raw[1024];
    char out[OUT_SIZE];
    char *tokens[MAX_TOKEN];
    int quit = 0;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        int count;
        clean_line(raw);
        if (raw[0] == '\0') {
            continue;
        }
        count = split_tokens(raw, tokens, MAX_TOKEN);
        if (count <= 0) {
            continue;
        }
        dispatch(&store, tokens, count, out, sizeof(out), &quit);
        if (quit) {
            break;
        }
        printf("%s\n", out);
    }
    return 0;
}
