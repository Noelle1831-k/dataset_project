#include "app.h"

static int dispatch(Store *store, char tokens[][TOKEN_MAX], int count) {
    char command[TOKEN_MAX];
    char out[OUTPUT_MAX];
    normalize_command(tokens[0], command, sizeof(command));
    if (strcmp(command, "ADD") == 0) {
        if (count != 5) {
            printf("ERR ARG\n");
            return 1;
        }
        add_clip(store, tokens[1], tokens[2], tokens[3], tokens[4], out, sizeof(out));
        printf("%s\n", out);
        return 1;
    }
    if (strcmp(command, "TRIM") == 0) {
        if (count != 4) {
            printf("ERR ARG\n");
            return 1;
        }
        trim_clip(store, tokens[1], tokens[2], tokens[3], out, sizeof(out));
        printf("%s\n", out);
        return 1;
    }
    if (strcmp(command, "DELETE") == 0) {
        if (count != 2) {
            printf("ERR ARG\n");
            return 1;
        }
        delete_clip(store, tokens[1], out, sizeof(out));
        printf("%s\n", out);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        long long steps = 0;
        if (count != 2 || !parse_int(tokens[1], &steps)) {
            printf("ERR ARG\n");
            return 1;
        }
        if (undo(store, steps)) {
            printf("OK %lld\n", steps);
        } else {
            printf("ERR UNDO\n");
        }
        return 1;
    }
    if (strcmp(command, "LIST") == 0) {
        if (count != 3) {
            printf("ERR ARG\n");
            return 1;
        }
        list_clips(store, tokens[1], tokens[2]);
        return 1;
    }
    if (strcmp(command, "RANK") == 0) {
        if (count != 2) {
            printf("ERR ARG\n");
            return 1;
        }
        rank_clips(store, tokens[1]);
        return 1;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return 1;
        }
        print_stats(store);
        return 1;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return 1;
        }
        return 0;
    }
    printf("ERR CMD\n");
    return 1;
}

int main(void) {
    static Store store;
    char line[4096];
    char tokens[TOKEN_LIMIT][TOKEN_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, TOKEN_LIMIT);
        if (count == 0) {
            continue;
        }
        if (!dispatch(&store, tokens, count)) {
            break;
        }
    }
    return 0;
}
