#include "app.h"

static int dispatch(State *state, char tokens[][MAX_TOKEN], int token_count,
                    const char *command, const char **error) {
    if (strcmp(command, "ADD") == 0) {
        if (token_count != 7) {
            *error = "SYNTAX";
            return 0;
        }
        int id = 0;
        int qty = 0;
        char name[NAME_LEN];
        char cond[COND_LEN];
        char folder[FOLDER_LEN];
        char tags[MAX_TAGS][TAG_LEN];
        int tag_count = 0;
        if (!parse_integer(tokens[1], 1, 9999, &id) ||
            !parse_identifier(tokens[2], 1, 18, name, NAME_LEN) ||
            !parse_integer(tokens[3], 1, 99, &qty)) {
            *error = "ARG";
            return 0;
        }
        if (!parse_condition(tokens[4], cond, COND_LEN)) {
            *error = "DOMAIN";
            return 0;
        }
        if (!parse_identifier(tokens[5], 1, 12, folder, FOLDER_LEN)) {
            *error = "ARG";
            return 0;
        }
        if (!parse_tags(tokens[6], tags, &tag_count, error)) {
            return 0;
        }
        long long value = 0;
        if (!mutate_add(state, id, name, qty, cond, folder, tags,
                        tag_count, &value, error)) {
            return 0;
        }
        printf("OK ADD %d %lld\n", id, value);
        return 1;
    }
    if (strcmp(command, "UPDATE") == 0) {
        int id = 0;
        char field[FIELD_LEN];
        char value[VALUE_LEN];
        if (!parse_update_args(tokens, token_count, &id, field, value, error)) {
            return 0;
        }
        if (!mutate_update(state, id, field, value, error)) {
            return 0;
        }
        printf("OK UPDATE %d\n", id);
        return 1;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (token_count != 2) {
            *error = "SYNTAX";
            return 0;
        }
        int id = 0;
        if (!parse_integer(tokens[1], 1, 9999, &id)) {
            *error = "ARG";
            return 0;
        }
        if (!mutate_remove(state, id, error)) {
            return 0;
        }
        printf("OK REMOVE %d\n", id);
        return 1;
    }
    if (strcmp(command, "SEARCH") == 0) {
        SearchFilter filter;
        if (!parse_search_args(tokens, token_count, &filter, error)) {
            return 0;
        }
        search_and_print(state, &filter);
        return 1;
    }
    if (strcmp(command, "RANK") == 0) {
        int count = 0;
        char key[FIELD_LEN];
        if (!parse_rank_args(tokens, token_count, &count, key, error)) {
            return 0;
        }
        rank_and_print(state, count, key);
        return 1;
    }
    if (strcmp(command, "STATS") == 0) {
        if (token_count != 1) {
            *error = "SYNTAX";
            return 0;
        }
        print_stats(state);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (token_count != 1) {
            *error = "SYNTAX";
            return 0;
        }
        char kind[KIND_LEN];
        int id = 0;
        if (!undo_last(state, kind, &id)) {
            *error = "EMPTY";
            return 0;
        }
        printf("UNDO %s %d\n", kind, id);
        return 1;
    }
    *error = "SYNTAX";
    return 0;
}

int main(void) {
    State state;
    init_state(&state);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[16][MAX_TOKEN];
        int count = split_words(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        char command[FIELD_LEN];
        int valid = parse_identifier(tokens[0], 1, 8, command, FIELD_LEN);
        if (valid && strcmp(command, "QUIT") == 0 && count == 1) {
            break;
        }
        const char *error = "SYNTAX";
        int ok = valid ? dispatch(&state, tokens, count, command, &error) : 0;
        if (!ok) {
            printf("ERR %s\n", error);
        }
    }
    return 0;
}
