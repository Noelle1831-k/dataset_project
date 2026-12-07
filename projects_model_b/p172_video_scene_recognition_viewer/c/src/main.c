#include "common.h"

static void drop_command(TokenList *tokens) {
    if (tokens->count == 0) {
        return;
    }
    for (size_t index = 1; index < tokens->count; index++) {
        snprintf(tokens->items[index - 1], MAX_TOKEN_LENGTH, "%s", tokens->items[index]);
    }
    tokens->count--;
}

static void handle_filter(Registry *store, const FieldMap *fields) {
    const char *allowed[] = {"min_score", "max_score", "label", "sort", "order"};
    if (!lex_only_fields(fields, allowed, 5)) {
        printf("ERR ARG\n");
        return;
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!lex_parse_bounded(fm_get(fields, "min_score", "0"), 0, 10000, &low) ||
        !lex_parse_bounded(fm_get(fields, "max_score", "10000"), 0, 10000, &high)) {
        printf("ERR ARG\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    const char *label = fm_has(fields, "label") ? fm_get(fields, "label", "") : NULL;
    if (label != NULL && !lex_valid_ident(label, LABEL_LIMIT)) {
        printf("ERR ARG\n");
        return;
    }
    const char *sort_text = fm_get(fields, "sort", "start");
    SortMode mode = SORT_START;
    if (strcmp(sort_text, "score") == 0) {
        mode = SORT_SCORE;
    } else if (strcmp(sort_text, "id") == 0) {
        mode = SORT_ID;
    } else if (strcmp(sort_text, "start") != 0) {
        printf("ERR ARG\n");
        return;
    }
    const char *order = fm_get(fields, "order", "asc");
    bool descending = false;
    if (strcmp(order, "desc") == 0) {
        descending = true;
    } else if (strcmp(order, "asc") != 0) {
        printf("ERR ARG\n");
        return;
    }
    Scene *selected = NULL;
    size_t count = 0;
    if (!srch_filter(store->items, store->count, low, high, label, mode, descending,
                     &selected, &count)) {
        printf("ERR ARG\n");
        return;
    }
    printf("FILTER count=%zu\n", count);
    for (size_t index = 0; index < count; index++) {
        met_print_scene("SCENE", &selected[index]);
    }
    free(selected);
}

static void handle_leaderboard(Registry *store, const FieldMap *fields) {
    const char *allowed[] = {"k"};
    int64_t limit = 0;
    if (!lex_exact_fields(fields, allowed, 1) ||
        !lex_parse_bounded(fm_get(fields, "k", ""), 1, 1000, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    Scene *selected = NULL;
    size_t count = 0;
    if (!srch_leaderboard(store->items, store->count, (size_t)limit, &selected, &count)) {
        printf("ERR ARG\n");
        return;
    }
    printf("LEADERBOARD count=%zu\n", count);
    for (size_t index = 0; index < count; index++) {
        const Scene *scene = &selected[index];
        printf("RANK rank=%zu id=%s score=%" PRId64 " dur=%" PRId64 " label=%s\n",
               index + 1, scene->ident, scene->score, scene->end - scene->start,
               scene->label);
    }
    free(selected);
}

static bool handle_line(Registry *store, JournalLog *journal, const char *line) {
    TokenList tokens;
    lex_tokenize(line, &tokens);
    if (tokens.count == 0) {
        return false;
    }
    char command[MAX_TOKEN_LENGTH];
    snprintf(command, sizeof(command), "%s", tokens.items[0]);
    lex_upper(command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return true;
    }
    drop_command(&tokens);
    if (strcmp(command, "REPORT") == 0) {
        if (tokens.count != 0) {
            printf("ERR ARG\n");
        } else {
            ReportStats stats = met_summarize(store->items, store->count);
            met_print_report(&stats);
        }
        return false;
    }
    FieldMap fields;
    if (!lex_parse_fields(&tokens, &fields) || !fields.syntax_ok) {
        if (strcmp(command, "FILTER") == 0 || strcmp(command, "LEADERBOARD") == 0 ||
            strcmp(command, "REPORT") == 0 ||
            strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
            strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0) {
            printf("%s\n", dom_status_error(ST_SYNTAX));
            return false;
        }
    }
    if (strcmp(command, "FILTER") == 0) {
        handle_filter(store, &fields);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        handle_leaderboard(store, &fields);
    } else if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
               strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0) {
        OpResult result;
        ops_handle(store, journal, command, &fields, &result);
        printf("%s\n", result.line);
    } else {
        printf("%s\n", dom_status_error(ST_COMMAND));
    }
    return false;
}

int main(void) {
    Registry store;
    JournalLog journal;
    reg_init(&store);
    jrn_init(&journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (handle_line(&store, &journal, line)) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&store);
    return 0;
}
