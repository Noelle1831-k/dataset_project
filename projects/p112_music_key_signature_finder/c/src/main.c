#include "app.h"

static int split_line(char *line, char **tokens, int maximum) {
    char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= maximum) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int dispatch(char **tokens, int token_count, Store *store, History *history) {
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0) {
        int ident = 0;
        int notes[NOTE_LIMIT];
        const char *error;
        if (token_count < 3) {
            printf("ERR ARG\n");
            return 0;
        }
        if (!parse_positive(tokens[1], &ident)) {
            printf("ERR ARG\n");
            return 0;
        }
        if (!parse_notes(&tokens[2], token_count - 2, notes, NOTE_LIMIT)) {
            printf("ERR NOTE\n");
            return 0;
        }
        if (strcmp(command, "ADD") == 0) {
            error = add_session(store, history, ident, notes, token_count - 2);
        } else {
            error = update_session(store, history, ident, notes,
                                   token_count - 2);
        }
        if (error != NULL) {
            printf("ERR %s\n", error);
            return 0;
        }
        printf("OK %s %d %d\n", command, ident, token_count - 2);
        return 0;
    }
    if (strcmp(command, "DELETE") == 0) {
        int ident = 0;
        const char *error;
        if (token_count != 2) {
            printf("ERR ARG\n");
            return 0;
        }
        if (!parse_positive(tokens[1], &ident)) {
            printf("ERR ARG\n");
            return 0;
        }
        error = delete_session(store, history, ident);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return 0;
        }
        printf("OK DELETE %d\n", ident);
        return 0;
    }
    if (strcmp(command, "FIND") == 0) {
        int ident = 0;
        Session *session;
        KeyResult result;
        char output[128];
        if (token_count != 2) {
            printf("ERR ARG\n");
            return 0;
        }
        if (!parse_positive(tokens[1], &ident)) {
            printf("ERR ARG\n");
            return 0;
        }
        session = query_lookup(store, ident);
        if (session == NULL) {
            printf("ERR NO_ID\n");
            return 0;
        }
        result = analyze_notes(session->notes, session->length);
        format_key(&result, output, sizeof(output));
        printf("KEY %s\n", output);
        return 0;
    }
    if (strcmp(command, "RANK") == 0) {
        int limit = 0;
        int count = 0;
        int index;
        KeyResult *ranked;
        if (token_count != 2) {
            printf("ERR ARG\n");
            return 0;
        }
        if (!parse_positive(tokens[1], &limit)) {
            printf("ERR ARG\n");
            return 0;
        }
        ranked = rank_collections(store, limit, &count);
        printf("RANK %d\n", count);
        for (index = 0; index < count; index += 1) {
            printf("ITEM %d %d %s %s %d\n", index + 1, ranked[index].ident,
                   pitch_name(ranked[index].tonic), ranked[index].mode,
                   ranked[index].confidence);
        }
        free(ranked);
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        KeyStats stats;
        char output[160];
        if (token_count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        stats = statistics(store);
        format_stats(&stats, output, sizeof(output));
        printf("%s\n", output);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        char action[8];
        int ident = 0;
        if (token_count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        if (!history_undo(history, store, action, &ident)) {
            printf("ERR NO_UNDO\n");
            return 0;
        }
        printf("UNDO %s %d %d\n", action, ident, store_count(store));
        return 0;
    }
    printf("ERR CMD\n");
    return 0;
}

int main(void) {
    Store store;
    History history;
    char line[8192];
    char *tokens[TOKEN_LIMIT];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int token_count;
        char *start = line;
        char *end;
        while (*start == ' ' || *start == '\t' || *start == '\r' ||
               *start == '\n') {
            start += 1;
        }
        if (*start == '\0') {
            continue;
        }
        end = start + strlen(start);
        while (end > start && (end[-1] == ' ' || end[-1] == '\t' ||
                               end[-1] == '\r' || end[-1] == '\n')) {
            end -= 1;
        }
        *end = '\0';
        token_count = split_line(start, tokens, TOKEN_LIMIT);
        if (token_count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(tokens, token_count, &store, &history);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
