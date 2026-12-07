#include "app.h"

static void dispatch(const Tokens *tokens, Store *store, History *history) {
    char out[160];
    if (strcmp(tokens->words[0], "ADD") == 0) {
        if (!token_arity(tokens, 5)) {
            puts("ERR SYNTAX");
            return;
        }
        int duration = 0;
        int quality = 0;
        int cuts = 0;
        int duration_ok = parse_int(tokens->words[2], 1000, 86400000, &duration);
        int quality_ok = parse_int(tokens->words[3], 0, 100, &quality);
        int cuts_ok = parse_int(tokens->words[4], 0, 1000, &cuts);
        if (!valid_id(tokens->words[1]) || !duration_ok || !quality_ok || !cuts_ok) {
            puts("ERR ARG");
            return;
        }
        add_clip(store, history, tokens->words[1], duration, quality, cuts, out,
                 sizeof(out));
        puts(out);
        return;
    }
    if (strcmp(tokens->words[0], "EDIT") == 0) {
        if (!token_arity(tokens, 5)) {
            puts("ERR SYNTAX");
            return;
        }
        Item *clip = tokens->count > 1 ? store_find(store, tokens->words[1]) : NULL;
        int cut_ms = 0;
        int transition = 0;
        int boost = 0;
        int cut_ok = parse_int(tokens->words[2], 0, 86400000, &cut_ms);
        int transition_ok = parse_int(tokens->words[3], 0, 2000, &transition);
        int boost_ok = parse_int(tokens->words[4], 0, 100, &boost);
        if (!valid_id(tokens->words[1]) || !cut_ok || !transition_ok || !boost_ok) {
            puts("ERR ARG");
            return;
        }
        if (clip != NULL && cut_ms > clip->duration_ms - 1000) {
            puts("ERR ARG");
            return;
        }
        edit_clip(store, history, tokens->words[1], cut_ms, transition, boost, out,
                  sizeof(out));
        puts(out);
        return;
    }
    if (strcmp(tokens->words[0], "DEL") == 0) {
        if (!token_arity(tokens, 2)) {
            puts("ERR SYNTAX");
            return;
        }
        if (!valid_id(tokens->words[1])) {
            puts("ERR ARG");
            return;
        }
        delete_clip(store, history, tokens->words[1], out, sizeof(out));
        puts(out);
        return;
    }
    if (strcmp(tokens->words[0], "UNDO") == 0) {
        if (!token_arity(tokens, 1)) {
            puts("ERR SYNTAX");
            return;
        }
        undo_clip(store, history, out, sizeof(out));
        puts(out);
        return;
    }
    if (strcmp(tokens->words[0], "LIST") == 0) {
        if (!token_arity(tokens, 2)) {
            puts("ERR SYNTAX");
            return;
        }
        int threshold = 0;
        if (!parse_int(tokens->words[1], 0, 10000, &threshold)) {
            puts("ERR ARG");
            return;
        }
        int capacity = (int)store->count;
        Item *matches = capacity > 0 ? (Item *)malloc((size_t)capacity * sizeof(Item)) : NULL;
        int count = list_clips(store, threshold, matches, capacity);
        printf("LIST %d\n", count);
        int i = 0;
        while (i < count) {
            clip_row(&matches[i], out, sizeof(out));
            puts(out);
            i += 1;
        }
        free(matches);
        return;
    }
    if (strcmp(tokens->words[0], "RANK") == 0) {
        if (!token_arity(tokens, 2)) {
            puts("ERR SYNTAX");
            return;
        }
        int wanted = 0;
        if (!parse_int(tokens->words[1], 1, 2048, &wanted)) {
            puts("ERR ARG");
            return;
        }
        int capacity = (int)store->count;
        Item *places = capacity > 0 ? (Item *)malloc((size_t)capacity * sizeof(Item)) : NULL;
        int count = ranked_clips(store, wanted, places, capacity);
        printf("RANK %d\n", count);
        int i = 0;
        while (i < count) {
            printf("%d %s %d\n", i + 1, places[i].id, score_of(&places[i]));
            i += 1;
        }
        free(places);
        return;
    }
    if (strcmp(tokens->words[0], "STATS") == 0) {
        if (!token_arity(tokens, 1)) {
            puts("ERR SYNTAX");
            return;
        }
        Stats stats;
        build_stats(store, &stats);
        format_stats(&stats, out, sizeof(out));
        puts(out);
        return;
    }
    puts("ERR SYNTAX");
}

int main(void) {
    Store store;
    History history;
    Tokens tokens;
    char line[4096];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        split_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.words[0], "QUIT") == 0 && tokens.count == 1) {
            break;
        }
        dispatch(&tokens, &store, &history);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
