#include "app.h"

#define DEFAULT_RANK 5

static void do_init(Kingdom *kingdom, bool *has, char (*tokens)[TOKEN_MAX], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    long long values[3];
    int i = 0;
    while (i < 3) {
        if (!parse_positive(tokens[i + 1], &values[i])) {
            printf("ERR ARG\n");
            return;
        }
        i += 1;
    }
    init_kingdom(kingdom, values[0], values[1], values[2]);
    *has = true;
    printf("OK INIT gold=%lld food=%lld stone=%lld tick=0 buildings=0\n",
           values[0], values[1], values[2]);
}

static void do_build(Kingdom *kingdom, char (*tokens)[TOKEN_MAX], int count) {
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    const char *name = tokens[1];
    const char *kind = tokens[2];
    if (!is_name(name) || !is_type(kind)) {
        printf("ERR ARG\n");
        return;
    }
    if (find_building(kingdom, name) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (kingdom->count >= MAX_BUILDINGS) {
        printf("ERR RANGE\n");
        return;
    }
    const long long *base = cost_of(kind);
    if (!can_pay(kingdom, base[0], base[1], base[2])) {
        printf("ERR RESOURCE\n");
        return;
    }
    capture(kingdom, "BUILD");
    const char *error = build(kingdom, name, kind);
    if (error != NULL) {
        drop_last(kingdom);
        printf("ERR %s\n", error);
        return;
    }
    printf("OK BUILD %s %s level=1 cost=%lld,%lld,%lld gold=%lld food=%lld stone=%lld\n",
           name, kind, base[0], base[1], base[2], kingdom->gold, kingdom->food, kingdom->stone);
}

static void do_upgrade(Kingdom *kingdom, char (*tokens)[TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    const char *name = tokens[1];
    int index = find_building(kingdom, name);
    if (index < 0) {
        printf("ERR MISSING\n");
        return;
    }
    Building *building = &kingdom->buildings[index];
    if (building->level >= MAX_LEVEL) {
        printf("ERR MAXLEVEL\n");
        return;
    }
    long long gold = 0;
    long long food = 0;
    long long stone = 0;
    upgrade_cost(building, &gold, &food, &stone);
    if (!can_pay(kingdom, gold, food, stone)) {
        printf("ERR RESOURCE\n");
        return;
    }
    capture(kingdom, "UPGRADE");
    const char *error = upgrade(kingdom, name);
    if (error != NULL) {
        drop_last(kingdom);
        printf("ERR %s\n", error);
        return;
    }
    printf("OK UPGRADE %s level=%lld cost=%lld,%lld,%lld gold=%lld food=%lld stone=%lld\n",
           name, building->level, gold, food, stone, kingdom->gold, kingdom->food,
           kingdom->stone);
}

static void do_demolish(Kingdom *kingdom, char (*tokens)[TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    const char *name = tokens[1];
    int index = find_building(kingdom, name);
    if (index < 0) {
        printf("ERR MISSING\n");
        return;
    }
    Building building = kingdom->buildings[index];
    long long gold = building.inv_gold / 2;
    long long food = building.inv_food / 2;
    long long stone = building.inv_stone / 2;
    capture(kingdom, "DEMOLISH");
    const char *error = demolish(kingdom, name);
    if (error != NULL) {
        drop_last(kingdom);
        printf("ERR %s\n", error);
        return;
    }
    printf("OK DEMOLISH %s refund=%lld,%lld,%lld buildings=%d\n", name, gold, food, stone,
           kingdom->count);
}

static void do_tick(Kingdom *kingdom, char (*tokens)[TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    long long amount = 0;
    if (!parse_positive(tokens[1], &amount)) {
        printf("ERR RANGE\n");
        return;
    }
    if (amount < 1 || amount > MAX_TICKS) {
        printf("ERR RANGE\n");
        return;
    }
    capture(kingdom, "TICK");
    tick(kingdom, amount);
    printf("OK TICK n=%lld tick=%lld gold=%lld food=%lld stone=%lld prestige=%lld defense=%lld army=%lld\n",
           amount, kingdom->tick, kingdom->gold, kingdom->food, kingdom->stone,
           kingdom->prestige, kingdom->defense, kingdom->army);
}

static void do_undo(Kingdom *kingdom, int count) {
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    char label[LABEL_MAX];
    if (!undo(kingdom, label)) {
        printf("ERR NOHISTORY\n");
        return;
    }
    printf("OK UNDO %s tick=%lld buildings=%d\n", label, kingdom->tick, kingdom->count);
}

static void dispatch(Kingdom *kingdom, char (*tokens)[TOKEN_MAX], int count) {
    const char *command = tokens[0];
    if (strcmp(command, "BUILD") == 0) {
        do_build(kingdom, tokens, count);
        return;
    }
    if (strcmp(command, "UPGRADE") == 0) {
        do_upgrade(kingdom, tokens, count);
        return;
    }
    if (strcmp(command, "DEMOLISH") == 0) {
        do_demolish(kingdom, tokens, count);
        return;
    }
    if (strcmp(command, "TICK") == 0) {
        do_tick(kingdom, tokens, count);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        do_undo(kingdom, count);
        return;
    }
    if (strcmp(command, "STATE") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return;
        }
        print_state(kingdom, kingdom_score(kingdom, score_building));
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return;
        }
        print_list(kingdom, score_building);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        if (count > 2) {
            printf("ERR ARG\n");
            return;
        }
        long long limit = DEFAULT_RANK;
        if (count == 2 && !parse_positive(tokens[1], &limit)) {
            printf("ERR ARG\n");
            return;
        }
        print_rank(kingdom, limit, score_building);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return;
        }
        print_stats(kingdom);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static Kingdom kingdom;
    bool has = false;
    char line[4096];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            do_init(&kingdom, &has, tokens, count);
        } else if (!has) {
            printf("ERR INIT\n");
        } else {
            dispatch(&kingdom, tokens, count);
        }
    }
    return 0;
}
