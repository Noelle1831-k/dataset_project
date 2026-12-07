#include "app.h"

static void print_ok(const char *verb, char tokens[][MAX_TOKEN]) {
    if (strcmp(verb, "DOC") == 0 || strcmp(verb, "PAGE") == 0) {
        printf("OK DOC %s\n", tokens[1]);
        return;
    }
    if (strcmp(verb, "ADD") == 0) {
        printf("OK ADD %s %s\n", tokens[1], tokens[2]);
        return;
    }
    if (strcmp(verb, "EDIT") == 0) {
        printf("OK EDIT %s %s %s\n", tokens[1], tokens[2], tokens[3]);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        printf("OK DEL %s %s\n", tokens[1], tokens[2]);
        return;
    }
    printf("OK LAYOUT %s %s\n", tokens[1], tokens[2]);
}

static int is_mutation(const char *verb) {
    return strcmp(verb, "DOC") == 0 || strcmp(verb, "ADD") == 0 ||
           strcmp(verb, "EDIT") == 0 || strcmp(verb, "DEL") == 0 ||
           strcmp(verb, "LAYOUT") == 0;
}

static void dispatch(State *state, History *history, char tokens[][MAX_TOKEN], int count) {
    const char *verb = tokens[0];
    if (!is_command(verb)) {
        printf("ERR %s\n", ERR_SYNTAX);
        return;
    }
    if (is_mutation(verb)) {
        HistoryEntry entry;
        history_capture(state, verb, tokens, count, &entry);
        const char *err = apply_verb(state, verb, tokens, count);
        if (err != NULL) {
            printf("ERR %s\n", err);
            return;
        }
        history_push(history, &entry);
        print_ok(verb, tokens);
        return;
    }
    if (strcmp(verb, "PAGE") == 0) {
        if (count != 2) {
            printf("ERR %s\n", ERR_SYNTAX);
            return;
        }
        if (!valid_id(tokens[1])) {
            printf("ERR %s\n", ERR_ID);
            return;
        }
        Doc *doc = find_doc(state, tokens[1]);
        if (doc == NULL) {
            printf("ERR %s\n", ERR_NOENT);
            return;
        }
        char *line = format_page(doc);
        if (line == NULL) {
            printf("ERR %s\n", ERR_STATE);
            return;
        }
        printf("%s\n", line);
        free(line);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        if (count != 3) {
            printf("ERR %s\n", ERR_SYNTAX);
            return;
        }
        if (!valid_type(tokens[1])) {
            printf("ERR %s\n", ERR_TYPE);
            return;
        }
        int limit = 0;
        if (!parse_units(tokens[2], 1, 64, &limit)) {
            printf("ERR %s\n", ERR_ARG);
            return;
        }
        RankEntry entries[MAX_DOCS];
        int found = rank_docs(state, tokens[1], limit, entries, MAX_DOCS);
        printf("RANK %d\n", found);
        int i = 0;
        while (i < found) {
            printf("%s %d\n", entries[i].id, entries[i].score);
            i += 1;
        }
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (count != 1) {
            printf("ERR %s\n", ERR_SYNTAX);
            return;
        }
        StatLine stats = summarize(state);
        char line[256];
        format_stats(&stats, line, sizeof(line));
        printf("%s\n", line);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR %s\n", ERR_SYNTAX);
            return;
        }
        const char *label = NULL;
        if (!history_undo(history, state, &label)) {
            printf("ERR %s\n", ERR_STATE);
            return;
        }
        printf("UNDO %s\n", label);
    }
}

int main(void) {
    State state;
    History history;
    init_state(&state);
    history_init(&history);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, &history, tokens, count);
    }
    history_free(&history);
    return 0;
}
