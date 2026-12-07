#include "app.h"

static Track all_tracks[MAX_TRACKS];

static void handle_add(const TokenList *tokens, Store *store, History *history, const char *label) {
    Track parsed;
    const char *err = validate_track_args(tokens, &parsed);
    if (err != NULL) {
        printf("ERR %s\n", err);
        return;
    }
    int features[4];
    features[0] = parsed.tempo;
    features[1] = parsed.energy;
    features[2] = parsed.valence;
    features[3] = parsed.acoustic;
    int ok = 0;
    if (strcmp(label, "ADD") == 0) {
        ok = add_track(store, history, parsed.id, features);
    } else {
        ok = set_track(store, history, parsed.id, features);
    }
    if (!ok) {
        printf("ERR %s\n", strcmp(label, "ADD") == 0 ? "DUP_ID" : "NO_ID");
        return;
    }
    Track *stored = store_get(store, parsed.id);
    if (stored == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    printf("OK %s %s %s %d\n", label, stored->id, stored->mood, stored->score);
}

static void handle_del(const TokenList *tokens, Store *store, History *history) {
    if (tokens->count != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(tokens->items[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!delete_track(store, history, tokens->items[1])) {
        printf("ERR NO_ID\n");
        return;
    }
    printf("OK DEL %s\n", tokens->items[1]);
}

static void handle_undo(const TokenList *tokens, Store *store, History *history) {
    if (tokens->count != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    if (!history_pop(history, &entry)) {
        printf("ERR EMPTY_HISTORY\n");
        return;
    }
    apply_snapshot(store, &entry);
    printf("OK UNDO %s %s\n", entry.op, entry.id);
}

static void handle_show(const TokenList *tokens, Store *store) {
    if (tokens->count != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(tokens->items[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    Track *track = store_get(store, tokens->items[1]);
    if (track == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    char line[160];
    format_show(track, line);
    printf("%s\n", line);
}

static void handle_list(const TokenList *tokens, Store *store) {
    if (tokens->count > 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    char mood[16];
    mood[0] = '\0';
    int use_mood = 0;
    if (tokens->count == 2) {
        if (!resolve_mood(tokens->items[1], mood)) {
            printf("ERR BAD_MOOD\n");
            return;
        }
        use_mood = 1;
    }
    int n = store_all(store, all_tracks);
    int shown = n;
    if (use_mood) {
        shown = filter_by_mood(all_tracks, n, mood, all_tracks);
    }
    printf("OK LIST %d\n", shown);
    int index = 0;
    while (index < shown) {
        printf("%s %s %d\n", all_tracks[index].id, all_tracks[index].mood,
               all_tracks[index].score);
        index += 1;
    }
}

static void handle_rank(const TokenList *tokens, Store *store) {
    if (tokens->count < 2 || tokens->count > 3) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    int k = 0;
    if (!parse_int(tokens->items[1], &k) || k < 1) {
        printf("ERR BAD_K\n");
        return;
    }
    char mood[16];
    mood[0] = '\0';
    int use_mood = 0;
    if (tokens->count == 3) {
        if (!resolve_mood(tokens->items[2], mood)) {
            printf("ERR BAD_MOOD\n");
            return;
        }
        use_mood = 1;
    }
    int n = store_all(store, all_tracks);
    if (use_mood) {
        n = filter_by_mood(all_tracks, n, mood, all_tracks);
    }
    int limit = rank_select(all_tracks, n, k, all_tracks);
    printf("OK RANK %d\n", limit);
    int position = 1;
    while (position <= limit) {
        const Track *track = &all_tracks[position - 1];
        printf("%d %s %d\n", position, track->id, track->score);
        position += 1;
    }
}

static void handle_stat(const TokenList *tokens, Store *store) {
    if (tokens->count != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    int n = store_all(store, all_tracks);
    Stats stats;
    compute_stats(all_tracks, n, &stats);
    char line[160];
    format_stats(&stats, line);
    printf("%s\n", line);
}

static void handle_help(const TokenList *tokens) {
    if (tokens->count != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    printf("OK HELP 9\n");
    printf("ADD\nSET\nDEL\nUNDO\nSHOW\nLIST\nRANK\nSTAT\nHELP\n");
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[1024];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        TokenList tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char cmd[MAX_TOKEN_LEN];
        upper_copy(tokens.items[0], cmd);
        if (strcmp(cmd, "QUIT") == 0) {
            printf("OK BYE\n");
            break;
        } else if (strcmp(cmd, "ADD") == 0) {
            handle_add(&tokens, &store, &history, "ADD");
        } else if (strcmp(cmd, "SET") == 0) {
            handle_add(&tokens, &store, &history, "SET");
        } else if (strcmp(cmd, "DEL") == 0) {
            handle_del(&tokens, &store, &history);
        } else if (strcmp(cmd, "UNDO") == 0) {
            handle_undo(&tokens, &store, &history);
        } else if (strcmp(cmd, "SHOW") == 0) {
            handle_show(&tokens, &store);
        } else if (strcmp(cmd, "LIST") == 0) {
            handle_list(&tokens, &store);
        } else if (strcmp(cmd, "RANK") == 0) {
            handle_rank(&tokens, &store);
        } else if (strcmp(cmd, "STAT") == 0) {
            handle_stat(&tokens, &store);
        } else if (strcmp(cmd, "HELP") == 0) {
            handle_help(&tokens);
        } else {
            printf("ERR UNKNOWN_CMD\n");
        }
        fflush(stdout);
    }
    store_free(&store);
    history_free(&history);
    return 0;
}
