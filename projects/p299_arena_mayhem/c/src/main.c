#include "app.h"

static int fill_args(const Tokens *tokens, Tokens *args) {
    int i = 0;
    args->count = tokens->count - 1;
    if (args->count > MAX_TOKENS) {
        return 0;
    }
    while (i < args->count) {
        snprintf(args->items[i], TOKEN_LEN, "%s", tokens->items[i + 1]);
        i += 1;
    }
    return 1;
}

static void print_result(const Result *res) {
    int i = 0;
    while (i < res->count) {
        printf("%s\n", res->lines[i]);
        i += 1;
    }
}

static void do_state(const Arena *arena) {
    printf("OK STATE %d %d %d %d %d %d\n", arena->tick, arena->count,
           arena_alive_count(arena), arena_sum_hp(arena), arena_sum_armor(arena),
           arena->kills);
}

static int handle_command(Arena *arena, History *history, const Tokens *tokens, const Tokens *args) {
    Result res;
    const char *cmd = tokens->items[0];
    const char *err = NULL;
    if (strcmp(cmd, "ADD") == 0) {
        do_add(arena, history, args, &res);
        print_result(&res);
        return 0;
    }
    if (strcmp(cmd, "MOVE") == 0) {
        do_move(arena, history, args, &res);
        print_result(&res);
        return 0;
    }
    if (strcmp(cmd, "ATTACK") == 0) {
        do_attack(arena, history, args, &res);
        print_result(&res);
        return 0;
    }
    if (strcmp(cmd, "PICKUP") == 0) {
        do_pickup(arena, history, args, &res);
        print_result(&res);
        return 0;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        do_undo(arena, history, args, &res);
        print_result(&res);
        return 0;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        do_query(arena, args, &res);
        print_result(&res);
        return 0;
    }
    if (strcmp(cmd, "STATE") == 0) {
        err = require_arity(args, 0);
        if (err != NULL) {
            result_error(&res, err);
        } else {
            do_state(arena);
            return 1;
        }
    } else if (strcmp(cmd, "STATS") == 0) {
        err = require_arity(args, 0);
        if (err != NULL) {
            result_error(&res, err);
        } else {
            do_stats(arena, &res);
        }
    } else {
        result_error(&res, "CMD");
    }
    print_result(&res);
    return 0;
}

int main(void) {
    Arena arena;
    History history;
    char line[MAX_LINE];
    arena_init(&arena);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        Tokens args;
        const char *err = NULL;
        if (split_tokens(line, &tokens) == 0) {
            continue;
        }
        if (tokens.count > MAX_TOKENS || !fill_args(&tokens, &args)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            if (args.count != 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            printf("OK BYE\n");
            history_clear(&history);
            return 0;
        }
        if (strcmp(tokens.items[0], "INIT") == 0) {
            int width = 0;
            int height = 0;
            err = require_arity(&args, 2);
            if (err == NULL) {
                err = parse_bounded(args.items[0], 1, 64, &width);
            }
            if (err == NULL) {
                err = parse_bounded(args.items[1], 1, 64, &height);
            }
            if (err != NULL) {
                printf("ERR %s\n", err);
                continue;
            }
            arena_reset(&arena, width, height);
            history_clear(&history);
            printf("OK INIT %d %d\n", width, height);
            continue;
        }
        if (!arena.ready) {
            printf("ERR STATE\n");
            continue;
        }
        handle_command(&arena, &history, &tokens, &args);
    }
    history_clear(&history);
    return 0;
}
