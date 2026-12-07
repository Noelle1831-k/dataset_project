#include "app.h"

static void handle_score(Store *store, char *tokens[], int count, char *out, size_t cap) {
    if (count != 2) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int rid = 0;
    if (!parse_id(tokens[1], &rid)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    Record *record = store_find_record(store, rid);
    if (record == NULL) {
        snprintf(out, cap, "ERR NO_RECORD");
        return;
    }
    int score = score_of(record->goals, record->assists, record->minutes, record->shots);
    snprintf(out, cap, "SCORE %d %s %d %d", rid, tier_of(score),
             bonus_of(record->goals, record->shots), penalty_of(record->minutes));
}

static void handle_top(Store *store, char *tokens[], int count, char *out, size_t cap) {
    if (count != 3) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    long long min_total = 0;
    if (!parse_integer(tokens[1], &min_total)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (min_total < 0 || min_total > 10000000LL) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    long long parsed_limit = 0;
    if (!parse_integer(tokens[2], &parsed_limit)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (parsed_limit < 1 || parsed_limit > 1000) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    Summary rows[1000];
    int found = top_rows(store, min_total, (int)parsed_limit, rows, 1000);
    format_top(rows, found, out, cap);
}

static void handle_stats(Store *store, int count, char *out, size_t cap) {
    if (count != 1) {
        snprintf(out, cap, "ERR ARG_COUNT");
        return;
    }
    int slots = store->record_count > 0 ? store->record_count : 1;
    Record *records = (Record *)malloc((size_t)slots * sizeof(Record));
    if (records == NULL) {
        snprintf(out, cap, "ERR NO_RECORD");
        return;
    }
    int found = query_records(store, records, slots);
    Stats stats;
    stats_of(records, found, &stats);
    int athletes = 0;
    for (int idx = 0; idx < store->athlete_count; idx += 1) {
        if (strcmp(store->athletes[idx].sport, store->sport) == 0) {
            athletes += 1;
        }
    }
    format_stats(athletes, &stats, out, cap);
    free(records);
}

void handle_line(Store *store, char *line, char *out, size_t cap) {
    char *tokens[MAX_TOKENS];
    int count = tokenize_line(line, tokens, MAX_TOKENS);
    if (count == 0) {
        out[0] = '\0';
        return;
    }
    char verb[64];
    command_of(tokens[0], verb, sizeof(verb));
    if (strcmp(verb, "INIT") == 0) {
        init_session(store, tokens, count, out, cap);
        return;
    }
    if (!store->initialized) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    if (strcmp(verb, "ADD") == 0) {
        add_athlete(store, tokens, count, out, cap);
    } else if (strcmp(verb, "RECORD") == 0) {
        add_record(store, tokens, count, out, cap);
    } else if (strcmp(verb, "EDIT") == 0) {
        edit_record(store, tokens, count, out, cap);
    } else if (strcmp(verb, "DEL") == 0) {
        delete_record(store, tokens, count, out, cap);
    } else if (strcmp(verb, "UNDO") == 0) {
        if (count != 1) {
            snprintf(out, cap, "ERR ARG_COUNT");
        } else {
            history_undo(store, out, cap);
        }
    } else if (strcmp(verb, "SCORE") == 0) {
        handle_score(store, tokens, count, out, cap);
    } else if (strcmp(verb, "TOP") == 0) {
        handle_top(store, tokens, count, out, cap);
    } else if (strcmp(verb, "STATS") == 0) {
        handle_stats(store, count, out, cap);
    } else {
        snprintf(out, cap, "ERR UNKNOWN");
    }
}

int run(void) {
    static Store store;
    static char output[MAX_OUTPUT];
    char line[MAX_LINE];
    store_init(&store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char probe[MAX_LINE];
        copy_text(probe, sizeof(probe), line);
        char *tokens[MAX_TOKENS];
        int count = tokenize_line(probe, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char verb[64];
        command_of(tokens[0], verb, sizeof(verb));
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        handle_line(&store, line, output, sizeof(output));
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
    }
    history_free(&store);
    return 0;
}

int main(void) {
    return run();
}
