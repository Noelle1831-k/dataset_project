#include "app.h"

#define TOKEN_LIMIT 10

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static const char *error_name(int code) {
    if (code == ERR_ARG) {
        return "ARG";
    }
    if (code == ERR_TYPE) {
        return "TYPE";
    }
    if (code == ERR_SLOT) {
        return "SLOT";
    }
    if (code == ERR_DUP) {
        return "DUP";
    }
    if (code == ERR_RESOURCE) {
        return "RESOURCE";
    }
    if (code == ERR_NOTFOUND) {
        return "NOTFOUND";
    }
    if (code == ERR_MAXLEVEL) {
        return "MAXLEVEL";
    }
    if (code == ERR_LIMIT) {
        return "LIMIT";
    }
    return "ARG";
}

static void print_query(const Town *town, char **args, int count) {
    if (count != 2) {
        fail("ARG");
        return;
    }
    if (strcmp(args[0], "ALL") != 0 && type_index(args[0]) < 0) {
        fail("TYPE");
        return;
    }
    int min_level = 0;
    if (!parse_integer(args[1], 0, MAX_LEVEL, &min_level)) {
        fail("ARG");
        return;
    }
    QueryRow rows[MAX_BUILDINGS];
    int total = query_rows(town, args[0], min_level, rows, MAX_BUILDINGS);
    printf("OK QUERY %d\n", total);
    int index = 0;
    while (index < total) {
        printf("B %d %s %d %d %d\n", rows[index].id,
               type_name(rows[index].type), rows[index].slot,
               rows[index].level, rows[index].score);
        index += 1;
    }
}

static void print_rank(const Town *town, char **args, int count) {
    if (count != 1) {
        fail("ARG");
        return;
    }
    int limit = 0;
    if (!parse_integer(args[0], 1, MAX_SLOTS, &limit)) {
        fail("ARG");
        return;
    }
    RankRow rows[MAX_BUILDINGS];
    int total = ranking_rows(town, limit, rows, MAX_BUILDINGS);
    printf("OK RANK %d\n", total);
    int index = 0;
    while (index < total) {
        printf("%d %d %d\n", index + 1, rows[index].id, rows[index].score);
        index += 1;
    }
}

static void print_stats(const Town *town, int count) {
    if (count != 0) {
        fail("ARG");
        return;
    }
    TownStats stats = analytics_stats(town);
    printf("OK STATS\n");
    printf("GOLD %d\n", stats.gold);
    printf("WOOD %d\n", stats.wood);
    printf("MANA %d\n", stats.mana);
    printf("TURN %d %d\n", stats.turn, stats.max_turn);
    printf("POP %d\n", stats.population);
    printf("HAPPY %d\n", stats.happiness);
    printf("PEAK %d\n", stats.peak_pop);
    printf("BUILDINGS %d\n", stats.buildings);
    printf("AVG_LEVEL %d\n", stats.average_level);
    printf("TOTAL_SCORE %d\n", stats.total_score);
    printf("TOP_SCORE %d\n", stats.top_score);
    printf("QUESTS %d\n", stats.quests);
}

static void print_state(const Town *town, int count) {
    if (count != 0) {
        fail("ARG");
        return;
    }
    printf("OK STATE\n");
    printf("RES %d %d %d\n", town->gold, town->wood, town->mana);
    printf("TURN %d %d\n", town->turn, town->max_turn);
    printf("POP %d\n", town->population);
    printf("HAPPY %d\n", town->happiness);
    printf("BUILDINGS %d\n", town->count);
    int index = 0;
    while (index < town->count) {
        Building item = town->buildings[index];
        printf("B %d %s %d %d\n", item.id, type_name(item.type), item.slot,
               item.level);
        index += 1;
    }
}

static void handle_build(Town *town, History *undo, char **args, int count) {
    if (count != 3) {
        fail("ARG");
        return;
    }
    int id = 0;
    int slot = 0;
    if (!parse_integer(args[0], 1, 999999, &id) ||
        !parse_integer(args[2], 1, MAX_SLOTS, &slot)) {
        fail("ARG");
        return;
    }
    Town snapshot = town_clone(town);
    int code = mutation_build(town, id, args[1], slot);
    if (code == ERR_OK) {
        history_push(undo, &snapshot);
        printf("OK BUILD %d\n", id);
    } else {
        fail(error_name(code));
    }
}

static void handle_upgrade(Town *town, History *undo, char **args, int count) {
    if (count != 1) {
        fail("ARG");
        return;
    }
    int id = 0;
    if (!parse_integer(args[0], 1, 999999, &id)) {
        fail("ARG");
        return;
    }
    Town snapshot = town_clone(town);
    int code = mutation_upgrade(town, id);
    if (code == ERR_OK) {
        history_push(undo, &snapshot);
        Building *item = find_by_id(town, id);
        printf("OK UPGRADE %d %d\n", id, item->level);
    } else {
        fail(error_name(code));
    }
}

static void handle_demolish(Town *town, History *undo, char **args, int count) {
    if (count != 1) {
        fail("ARG");
        return;
    }
    int id = 0;
    if (!parse_integer(args[0], 1, 999999, &id)) {
        fail("ARG");
        return;
    }
    Town snapshot = town_clone(town);
    DemolishResult result = mutation_demolish(town, id);
    if (result.code == ERR_OK) {
        history_push(undo, &snapshot);
        printf("OK DEMOLISH %d %d\n", id, result.refund);
    } else {
        fail(error_name(result.code));
    }
}

static void handle_tick(Town *town, History *undo, char **args, int count) {
    if (count != 1) {
        fail("ARG");
        return;
    }
    int turns = 0;
    if (!parse_integer(args[0], 1, 1000, &turns)) {
        fail("ARG");
        return;
    }
    Town snapshot = town_clone(town);
    TickResult result = mutation_tick(town, turns);
    if (result.code == ERR_OK) {
        history_push(undo, &snapshot);
        printf("OK TICK %d G %d W %d M %d P %d H %d\n", turns,
               result.town.gold, result.town.wood, result.town.mana,
               result.town.population, result.town.happiness);
    } else {
        fail(error_name(result.code));
    }
}

static void dispatch(Town *town, History *undo, const char *cmd,
                     char **args, int count) {
    if (strcmp(cmd, "INIT") == 0) {
        if (count != 4) {
            fail("ARG");
            return;
        }
        int gold = 0;
        int wood = 0;
        int mana = 0;
        int max_turn = 0;
        if (!parse_integer(args[0], 0, 1000000000, &gold) ||
            !parse_integer(args[1], 0, 1000000000, &wood) ||
            !parse_integer(args[2], 0, 1000000000, &mana) ||
            !parse_integer(args[3], 1, 100000, &max_turn)) {
            fail("ARG");
            return;
        }
        town_reset(town, gold, wood, mana, max_turn);
        history_clear(undo);
        printf("OK INIT\n");
        return;
    }
    if (!town->initialized) {
        fail("NO_INIT");
        return;
    }
    if (strcmp(cmd, "BUILD") == 0) {
        handle_build(town, undo, args, count);
    } else if (strcmp(cmd, "UPGRADE") == 0) {
        handle_upgrade(town, undo, args, count);
    } else if (strcmp(cmd, "DEMOLISH") == 0) {
        handle_demolish(town, undo, args, count);
    } else if (strcmp(cmd, "TICK") == 0) {
        handle_tick(town, undo, args, count);
    } else if (strcmp(cmd, "QUERY") == 0) {
        print_query(town, args, count);
    } else if (strcmp(cmd, "RANK") == 0) {
        print_rank(town, args, count);
    } else if (strcmp(cmd, "STATS") == 0) {
        print_stats(town, count);
    } else if (strcmp(cmd, "STATE") == 0) {
        print_state(town, count);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (count != 0) {
            fail("ARG");
        } else {
            Town restored;
            if (history_undo(undo, &restored)) {
                *town = restored;
                printf("OK UNDO\n");
            } else {
                fail("EMPTY");
            }
        }
    } else {
        fail("CMD");
    }
}

int main(void) {
    Town town;
    History undo;
    char line[1024];
    char *tokens[TOKEN_LIMIT];
    town.initialized = 0;
    undo.count = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, TOKEN_LIMIT);
        if (count == 0) {
            continue;
        }
        char *cmd = command_key(tokens[0]);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        dispatch(&town, &undo, cmd, tokens + 1, count - 1);
    }
    return 0;
}
