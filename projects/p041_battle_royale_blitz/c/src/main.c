#include "app.h"

static const int MIN_SIDE = 2;
static const int MAX_SIDE = 64;

void handle_init(Arena **arena_ptr, char tokens[][TOKEN_LEN], int ntok) {
    int n = 0;
    if (ntok != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_int(tokens[1], &n)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (n < MIN_SIDE || n > MAX_SIDE) {
        printf("ERR RANGE\n");
        return;
    }
    arena_destroy(*arena_ptr);
    *arena_ptr = arena_create(n);
    if (*arena_ptr == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    printf("OK INIT %d\n", n);
}

static void state_line(const Arena *a) {
    printf("STATE %d %d %d %d %d %d\n", a->n, a->zw, a->zh, count_alive(a),
        a->kills, history_depth(a));
}

void route(Arena **arena_ptr, const char *name, char tokens[][TOKEN_LEN], int ntok) {
    Arena *a = *arena_ptr;
    if (strcmp(name, "INIT") == 0) {
        handle_init(arena_ptr, tokens, ntok);
        return;
    }
    if (strcmp(name, "SPAWN") == 0) {
        do_spawn(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "LOOT") == 0) {
        do_loot(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "MOVE") == 0) {
        do_move(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "ZONE") == 0) {
        do_zone(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "ATTACK") == 0) {
        do_attack(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "SQUAD") == 0) {
        do_squad(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        do_undo(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "RANK") == 0) {
        do_rank(a, tokens, ntok);
        return;
    }
    if (strcmp(name, "STATE") == 0) {
        if (a == NULL) {
            printf("ERR NO_INIT\n");
            return;
        }
        if (ntok != 1) {
            printf("ERR BAD_ARGS\n");
            return;
        }
        state_line(a);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        if (a == NULL) {
            printf("ERR NO_INIT\n");
            return;
        }
        if (ntok != 1) {
            printf("ERR BAD_ARGS\n");
            return;
        }
        do_stats(a);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Arena *arena = NULL;
    char line[1024];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int ntok = split_line(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        to_upper(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        route(&arena, tokens[0], tokens, ntok);
    }
    arena_destroy(arena);
    return 0;
}
