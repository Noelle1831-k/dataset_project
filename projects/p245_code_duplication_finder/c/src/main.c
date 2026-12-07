#include "app.h"

#include <ctype.h>

static void upper_command(const char *source, char *target, size_t capacity) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

static void handle(char *fields[], int field_count, Store *store, char command[]) {
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0) {
        if (field_count != 5) {
            printf("ERR ARGS\n");
            return;
        }
        long long block_id = 0;
        long long line_no = 0;
        if (!parse_int_range(fields[1], 1, 999999, &block_id)) {
            printf("ERR ID\n");
            return;
        }
        if (!parse_int_range(fields[3], 1, 1000000000LL, &line_no)) {
            printf("ERR LINE\n");
            return;
        }
        if (!valid_name(fields[2], FILE_LEN)) {
            printf("ERR FILE\n");
            return;
        }
        char tokens[MAX_TOKENS][TOKEN_LEN + 1];
        memset(tokens, 0, sizeof(tokens));
        if (!parse_tokens(fields[4], tokens)) {
            printf("ERR TOKENS\n");
            return;
        }
        const char *error;
        if (strcmp(command, "ADD") == 0) {
            error = add_block(store, (int)block_id, fields[2], line_no, tokens);
            if (error == NULL) {
                printf("OK ADD %lld\n", block_id);
            } else {
                printf("%s\n", error);
            }
            return;
        }
        error = update_block(store, (int)block_id, fields[2], line_no, tokens);
        if (error == NULL) {
            printf("OK UPDATE %lld\n", block_id);
        } else {
            printf("%s\n", error);
        }
        return;
    }
    if (strcmp(command, "DELETE") == 0) {
        if (field_count != 2) {
            printf("ERR ARGS\n");
            return;
        }
        long long block_id = 0;
        if (!parse_int_range(fields[1], 1, 999999, &block_id)) {
            printf("ERR ID\n");
            return;
        }
        const char *error = delete_block(store, (int)block_id);
        if (error == NULL) {
            printf("OK DELETE %lld\n", block_id);
        } else {
            printf("%s\n", error);
        }
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (field_count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        char message[64];
        if (!undo(store, message, sizeof(message))) {
            printf("ERR HISTORY\n");
        } else {
            printf("%s\n", message);
        }
        return;
    }
    if (strcmp(command, "DUP") == 0) {
        if (field_count != 2 && field_count != 3) {
            printf("ERR ARGS\n");
            return;
        }
        long long threshold = 0;
        long long limit = 20;
        if (!parse_int_range(fields[1], 0, 10000, &threshold)) {
            printf("ERR NUM\n");
            return;
        }
        if (field_count == 3 && !parse_int_range(fields[2], 1, 100, &limit)) {
            printf("ERR LIMIT\n");
            return;
        }
        find_pairs(store, (int)threshold, (int)limit);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        if (field_count != 4) {
            printf("ERR ARGS\n");
            return;
        }
        if (!valid_prefix(fields[1])) {
            printf("ERR PREFIX\n");
            return;
        }
        long long min_line = 0;
        long long max_line = 0;
        if (!parse_int_range(fields[2], 1, 1000000000LL, &min_line)) {
            printf("ERR LINE\n");
            return;
        }
        if (!parse_int_range(fields[3], 1, 1000000000LL, &max_line)) {
            printf("ERR LINE\n");
            return;
        }
        if (min_line > max_line) {
            printf("ERR RANGE\n");
            return;
        }
        list_blocks(store, fields[1], min_line, max_line);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (field_count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        print_stats(store);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Store store;
    store_init(&store);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *fields[16];
        int field_count = split_fields(line, fields, 16);
        if (field_count <= 0) {
            continue;
        }
        char command[16];
        upper_command(fields[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            if (field_count == 1) {
                return 0;
            }
            printf("ERR ARGS\n");
            continue;
        }
        handle(fields, field_count, &store, command);
    }
    return 0;
}
