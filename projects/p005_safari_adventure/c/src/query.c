#include "app.h"

void print_animal(const Animal *animal) {
    int tracked = animal->tracked ? 1 : 0;
    printf("ANIMAL id=%s species=%s habitat=%s rarity=%d points=%d tracked=%d dist=%d photos=%d score=%d\n",
        animal->id, animal->species, animal->habitat, animal->rarity, animal->points,
        tracked, animal->distance, animal->photos, animal->score);
}

void query_state(const Engine *engine) {
    printf("STATE terrain=%s day=%d water=%d supplies=%d animals=%d tracked=%d score=%d\n",
        engine->terrain, engine->day, engine->water, engine->supplies,
        engine->animal_count, tracked_count(engine), total_score(engine));
}

void query_list(const Engine *engine, const char *habitat, const char *mode) {
    bool habitat_ok = valid_terrain(habitat) || strcmp(habitat, "any") == 0;
    bool mode_ok = strcmp(mode, "any") == 0 || strcmp(mode, "tracked") == 0 || strcmp(mode, "untracked") == 0;
    if (!habitat_ok || !mode_ok) {
        printf("ERR QUERY\n");
        return;
    }
    Animal rows[MAX_ANIMALS];
    int total = sorted_animals(engine, rows, MAX_ANIMALS);
    int matched = 0;
    int subtotal = 0;
    for (int index = 0; index < total; index += 1) {
        if (strcmp(habitat, "any") != 0 && strcmp(rows[index].habitat, habitat) != 0) {
            continue;
        }
        if (strcmp(mode, "tracked") == 0 && !rows[index].tracked) {
            continue;
        }
        if (strcmp(mode, "untracked") == 0 && rows[index].tracked) {
            continue;
        }
        matched += 1;
        subtotal += rows[index].score;
    }
    printf("LIST count=%d total_score=%d\n", matched, subtotal);
    for (int index = 0; index < total; index += 1) {
        if (strcmp(habitat, "any") != 0 && strcmp(rows[index].habitat, habitat) != 0) {
            continue;
        }
        if (strcmp(mode, "tracked") == 0 && !rows[index].tracked) {
            continue;
        }
        if (strcmp(mode, "untracked") == 0 && rows[index].tracked) {
            continue;
        }
        print_animal(&rows[index]);
    }
}

void query_rank(const Engine *engine, int limit) {
    Animal rows[MAX_ANIMALS];
    int count = rank_animals(engine, rows, limit);
    printf("RANK count=%d\n", count);
    for (int index = 0; index < count; index += 1) {
        print_animal(&rows[index]);
    }
}

void cmd_query(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    if (!engine->initialized) {
        printf("ERR STATE\n");
        return;
    }
    if (count == 2 && strcmp(tokens[1], "STATE") == 0) {
        query_state(engine);
        return;
    }
    if (count == 2 && strcmp(tokens[1], "STATS") == 0) {
        cmd_stats(engine);
        return;
    }
    if (count == 4 && strcmp(tokens[1], "LIST") == 0) {
        query_list(engine, tokens[2], tokens[3]);
        return;
    }
    if (count == 3 && strcmp(tokens[1], "RANK") == 0) {
        int limit = 0;
        if (!parse_int(tokens[2], &limit)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!in_range(limit, 1, 64)) {
            printf("ERR RANGE\n");
            return;
        }
        query_rank(engine, limit);
        return;
    }
    printf("ERR QUERY\n");
}
