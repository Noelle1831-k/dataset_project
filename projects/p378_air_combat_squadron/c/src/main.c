#include "app.h"

static int is_command(const char *text, const char *name) {
    size_t len = strlen(text);
    if (len != strlen(name)) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        unsigned char left = (unsigned char)text[i];
        unsigned char right = (unsigned char)name[i];
        if (toupper(left) != toupper(right)) {
            return 0;
        }
    }
    return 1;
}

int cmd_init(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    if (n != 4) {
        printf("ERR ARG\n");
        return 0;
    }
    int credits = 0;
    int fuel = 0;
    if (!parse_word(tokens[1], 20)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[2], 0, MAX_CREDITS, &credits)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_int(tokens[3], 0, MAX_FUEL, &fuel)) {
        printf("ERR ARG\n");
        return 0;
    }
    history_clear(hist);
    squadron_reset(sq, tokens[1], credits, fuel);
    printf("OK INIT %s %d %d\n", tokens[1], credits, fuel);
    return 0;
}

int cmd_state(Squadron *sq, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    (void)tokens;
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (n != 1) {
        printf("ERR ARG\n");
        return 0;
    }
    printf("OK STATE %s %d %d %d %d %d\n", sq->name, sq->credits, sq->fuel, sq->turn, squadron_count(sq), squadron_total_power(sq));
    return 0;
}

int dispatch(Squadron *sq, History *hist, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    if (is_command(tokens[0], "INIT")) {
        return cmd_init(sq, hist, tokens, n);
    }
    if (is_command(tokens[0], "ADD")) {
        return cmd_add(sq, hist, tokens, n);
    }
    if (is_command(tokens[0], "UPGRADE")) {
        return cmd_upgrade(sq, hist, tokens, n);
    }
    if (is_command(tokens[0], "MISSION")) {
        return cmd_mission(sq, hist, tokens, n);
    }
    if (is_command(tokens[0], "UNDO")) {
        if (n != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        return cmd_undo(sq, hist);
    }
    if (is_command(tokens[0], "RANK")) {
        return cmd_rank(sq, tokens, n);
    }
    if (is_command(tokens[0], "QUERY")) {
        return cmd_query(sq, tokens, n);
    }
    if (is_command(tokens[0], "STATS")) {
        if (n != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        return cmd_stats(sq);
    }
    if (is_command(tokens[0], "STATE")) {
        return cmd_state(sq, tokens, n);
    }
    printf("ERR CMD\n");
    return 0;
}

int main(void) {
    Squadron sq;
    squadron_reset(&sq, "none", 0, 0);
    History *hist = history_create();
    if (hist == NULL) {
        return 0;
    }
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int n = tokenize_line(line, tokens);
        if (n == 0) {
            continue;
        }
        if (is_command(tokens[0], "QUIT")) {
            break;
        }
        dispatch(&sq, hist, tokens, n);
    }
    history_destroy(hist);
    return 0;
}
