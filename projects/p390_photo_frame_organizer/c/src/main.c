#include "app.h"

static Store store_state;
static History history_state;

static void handle_line(char tokens[MAX_TOKENS][TOKEN_LEN], int count) {
    const char *cmd = tokens[0];
    if (!is_command_word(cmd)) {
        print_err("CMD");
        return;
    }

    if (strcmp(cmd, "FRAME") == 0) {
        if (!token_count_is(count, 7)) {
            print_err("ARGS");
            return;
        }
        long long width = 0;
        long long height = 0;
        long long rating = 0;
        if (!parse_ranged(tokens[4], 1, 9999, &width)) {
            print_err("RANGE");
            return;
        }
        if (!parse_ranged(tokens[5], 1, 9999, &height)) {
            print_err("RANGE");
            return;
        }
        if (!parse_ranged(tokens[6], 0, 10000, &rating)) {
            print_err("RANGE");
            return;
        }
        cmd_add_frame(&store_state, &history_state, tokens[1], tokens[2], tokens[3], (int)width, (int)height, (int)rating);
        return;
    }

    if (strcmp(cmd, "CATEGORY") == 0) {
        if (!token_count_is(count, 3)) {
            print_err("ARGS");
            return;
        }
        cmd_add_category(&store_state, &history_state, tokens[1], tokens[2]);
        return;
    }

    if (strcmp(cmd, "TAG") == 0) {
        if (!token_count_is(count, 3)) {
            print_err("ARGS");
            return;
        }
        cmd_add_tag(&store_state, &history_state, tokens[1], tokens[2]);
        return;
    }

    if (strcmp(cmd, "UPDATE") == 0) {
        if (!token_count_is(count, 3)) {
            print_err("ARGS");
            return;
        }
        long long rating = 0;
        if (!parse_ranged(tokens[2], 0, 10000, &rating)) {
            print_err("RANGE");
            return;
        }
        cmd_update_rating(&store_state, &history_state, tokens[1], (int)rating);
        return;
    }

    if (strcmp(cmd, "DELETE") == 0) {
        if (!token_count_is(count, 2)) {
            print_err("ARGS");
            return;
        }
        cmd_delete_frame(&store_state, &history_state, tokens[1]);
        return;
    }

    if (strcmp(cmd, "SEARCH") == 0) {
        if (!token_count_is(count, 4)) {
            print_err("ARGS");
            return;
        }
        long long floorValue = 0;
        if (!parse_ranged(tokens[2], 0, 10000, &floorValue)) {
            print_err("RANGE");
            return;
        }
        cmd_search(&store_state, tokens[1], (int)floorValue, tokens[3]);
        return;
    }

    if (strcmp(cmd, "APPLY") == 0) {
        if (!token_count_is(count, 3)) {
            print_err("ARGS");
            return;
        }
        cmd_apply_frame(&store_state, &history_state, tokens[1], tokens[2]);
        return;
    }

    if (strcmp(cmd, "RANK") == 0) {
        if (!token_count_is(count, 2)) {
            print_err("ARGS");
            return;
        }
        long long k = 0;
        if (!parse_digits(tokens[1], &k)) {
            print_err("RANGE");
            return;
        }
        cmd_rank(&store_state, (int)k);
        return;
    }

    if (strcmp(cmd, "STATS") == 0) {
        if (!token_count_is(count, 1)) {
            print_err("ARGS");
            return;
        }
        cmd_stats(&store_state);
        return;
    }

    if (strcmp(cmd, "HISTORY") == 0) {
        if (!token_count_is(count, 1)) {
            print_err("ARGS");
            return;
        }
        history_render(&history_state, HISTORY_LIMIT);
        return;
    }

    if (strcmp(cmd, "UNDO") == 0) {
        if (!token_count_is(count, 1)) {
            print_err("ARGS");
            return;
        }
        cmd_undo(&store_state, &history_state);
        return;
    }

    if (strcmp(cmd, "CATLIST") == 0) {
        if (!token_count_is(count, 2)) {
            print_err("ARGS");
            return;
        }
        cmd_catlist(&store_state, tokens[1]);
        return;
    }

    if (strcmp(cmd, "TAGSCAN") == 0) {
        if (!token_count_is(count, 2)) {
            print_err("ARGS");
            return;
        }
        cmd_tagscan(&store_state, tokens[1]);
        return;
    }

    if (strcmp(cmd, "PHOTO") == 0) {
        if (!token_count_is(count, 2)) {
            print_err("ARGS");
            return;
        }
        cmd_photo(&store_state, tokens[1]);
        return;
    }

    print_err("CMD");
}

int main(void) {
    char line[2048];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    store_init(&store_state);
    history_state.count = 0;
    history_state.seq = 0;
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        handle_line(tokens, count);
    }
    return 0;
}
