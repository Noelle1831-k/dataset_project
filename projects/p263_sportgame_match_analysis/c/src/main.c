#include "app.h"

#define APP_MAX_TOKENS 16
#define APP_LINE_SIZE 4096

static char lower_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return (char)(ch - 'A' + 'a');
    }
    return ch;
}

static bool same_word(const char *left, const char *right) {
    size_t index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (lower_char(left[index]) != lower_char(right[index])) {
            return false;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

static void print_match(const Match *record) {
    printf("MATCH %s %s %s %d %d %d %d %d\n", record->id, record->sport,
           record->player, record->goals, record->assists, record->minutes,
           record->rating, performance_score(record));
}

static const char *execute(char *tokens[], size_t count, Store *store,
                           History *history) {
    char *const *args = tokens + 1;
    size_t arg_count = count - 1;
    const char *error = NULL;
    MutationResult result;
    if (same_word(tokens[0], "ADD")) {
        AddFields fields;
        error = parse_add((char **)args, arg_count, &fields);
        if (error != NULL) {
            return error;
        }
        error = apply_add(store, history, &fields, &result);
        if (error != NULL) {
            return error;
        }
        printf("OK %s %s\n", result.action, result.id);
        return NULL;
    }
    if (same_word(tokens[0], "UPDATE")) {
        UpdateFields fields;
        error = parse_update((char **)args, arg_count, &fields);
        if (error != NULL) {
            return error;
        }
        error = apply_update(store, history, &fields, &result);
        if (error != NULL) {
            return error;
        }
        printf("OK %s %s\n", result.action, result.id);
        return NULL;
    }
    if (same_word(tokens[0], "DELETE")) {
        char id[APP_ID_SIZE];
        error = parse_id((char **)args, arg_count, id);
        if (error != NULL) {
            return error;
        }
        error = apply_delete(store, history, id, &result);
        if (error != NULL) {
            return error;
        }
        printf("OK %s %s\n", result.action, result.id);
        return NULL;
    }
    if (same_word(tokens[0], "UNDO")) {
        if (arg_count != 0) {
            return "SYNTAX";
        }
        error = apply_undo(store, history, &result);
        if (error != NULL) {
            return error;
        }
        printf("OK UNDO %s %s\n", result.action, result.id);
        return NULL;
    }
    if (same_word(tokens[0], "LIST")) {
        ListOptions options;
        memset(&options, 0, sizeof(options));
        error = parse_list((char **)args, arg_count, &options);
        if (error != NULL) {
            return error;
        }
        MatchList matches;
        error = query_list(store, options.has_sport, options.sport,
                           options.has_minimum, options.minimum, &matches);
        if (error != NULL) {
            return error;
        }
        printf("LIST %zu\n", matches.count);
        for (size_t index = 0; index < matches.count; ++index) {
            print_match(&matches.items[index]);
        }
        match_list_free(&matches);
        return NULL;
    }
    if (same_word(tokens[0], "TOP")) {
        TopOptions options;
        memset(&options, 0, sizeof(options));
        error = parse_top((char **)args, arg_count, &options);
        if (error != NULL) {
            return error;
        }
        MatchList matches;
        error = query_filter(store, options.has_sport, options.sport, false, 0,
                             &matches);
        if (error != NULL) {
            return error;
        }
        MatchList ranked;
        if (!rank_matches(&matches, options.limit, &ranked)) {
            match_list_free(&matches);
            return "NOMEM";
        }
        printf("TOP %zu\n", ranked.count);
        for (size_t index = 0; index < ranked.count; ++index) {
            printf("RANK %zu %s %d\n", index + 1, ranked.items[index].id,
                   performance_score(&ranked.items[index]));
        }
        match_list_free(&ranked);
        match_list_free(&matches);
        return NULL;
    }
    if (same_word(tokens[0], "STATS")) {
        StatsOptions options;
        memset(&options, 0, sizeof(options));
        error = parse_stats((char **)args, arg_count, &options);
        if (error != NULL) {
            return error;
        }
        MatchList matches;
        error = query_filter(store, options.has_sport, options.sport, false, 0,
                             &matches);
        if (error != NULL) {
            return error;
        }
        StatsSummary summary;
        summarize(&matches, &summary);
        print_stats(&summary);
        match_list_free(&matches);
        return NULL;
    }
    return "UNKNOWN";
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[APP_LINE_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[APP_MAX_TOKENS];
        size_t count = 0;
        char *token = strtok(line, " \t\r\n");
        while (token != NULL && count < APP_MAX_TOKENS) {
            tokens[count] = token;
            count += 1;
            token = strtok(NULL, " \t\r\n");
        }
        if (count == 0) {
            continue;
        }
        if (same_word(tokens[0], "QUIT")) {
            break;
        }
        const char *error = execute(tokens, count, &store, &history);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
