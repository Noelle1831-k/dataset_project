#include "app.h"

void cmd_init(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_terrain(tokens[1])) {
        printf("ERR TERRAIN\n");
        return;
    }
    int water = 0;
    int supplies = 0;
    if (!parse_int(tokens[2], &water) || !parse_int(tokens[3], &supplies)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(water, 0, 100000) || !in_range(supplies, 0, 100000)) {
        printf("ERR RANGE\n");
        return;
    }
    reset_state(engine);
    engine->initialized = 1;
    copy_text(engine->terrain, sizeof(engine->terrain), tokens[1]);
    engine->water = water;
    engine->supplies = supplies;
    printf("OK INIT %s day=0 water=%d supplies=%d\n", tokens[1], water, supplies);
}

void cmd_add(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    if (count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!engine->initialized) {
        printf("ERR STATE\n");
        return;
    }
    if (!valid_word(tokens[1], 16, true)) {
        printf("ERR ID\n");
        return;
    }
    if (find_animal(engine, tokens[1]) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!valid_word(tokens[2], 24, false)) {
        printf("ERR SPECIES\n");
        return;
    }
    if (!valid_terrain(tokens[3])) {
        printf("ERR TERRAIN\n");
        return;
    }
    int rarity = 0;
    int points = 0;
    if (!parse_int(tokens[4], &rarity) || !parse_int(tokens[5], &points)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(rarity, 1, 5) || !in_range(points, 1, 1000)) {
        printf("ERR RANGE\n");
        return;
    }
    if (engine->animal_count >= MAX_ANIMALS) {
        printf("ERR CAPACITY\n");
        return;
    }
    push_snapshot(engine);
    Animal animal;
    memset(&animal, 0, sizeof(animal));
    copy_text(animal.id, sizeof(animal.id), tokens[1]);
    copy_text(animal.species, sizeof(animal.species), tokens[2]);
    copy_text(animal.habitat, sizeof(animal.habitat), tokens[3]);
    animal.rarity = rarity;
    animal.points = points;
    animal.score = points;
    add_animal(engine, &animal);
    printf("OK ADD id=%s animals=%d\n", tokens[1], engine->animal_count);
}

void cmd_track(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!engine->initialized) {
        printf("ERR STATE\n");
        return;
    }
    Animal *animal = find_animal(engine, tokens[1]);
    if (animal == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    int distance = 0;
    if (!parse_int(tokens[2], &distance)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(distance, 1, 500)) {
        printf("ERR RANGE\n");
        return;
    }
    int factor = 1;
    if (strcmp(engine->terrain, "delta") == 0) {
        factor = 2;
    } else if (strcmp(engine->terrain, "highland") == 0) {
        factor = 3;
    }
    int water_cost = distance * factor;
    if (engine->water < water_cost || engine->supplies < 1) {
        printf("ERR RESOURCE\n");
        return;
    }
    push_snapshot(engine);
    engine->water -= water_cost;
    engine->supplies -= 1;
    engine->day += 1;
    animal->tracked = 1;
    animal->distance += distance;
    int gain = distance / 2 + animal->rarity;
    animal->score += gain;
    printf("OK TRACK id=%s gain=%d water=%d supplies=%d score=%d\n",
        animal->id, gain, engine->water, engine->supplies, animal->score);
}

void cmd_photo(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!engine->initialized) {
        printf("ERR STATE\n");
        return;
    }
    Animal *animal = find_animal(engine, tokens[1]);
    if (animal == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!animal->tracked) {
        printf("ERR UNTRACKED\n");
        return;
    }
    int quality = 0;
    if (!parse_int(tokens[2], &quality)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!in_range(quality, 1, 10)) {
        printf("ERR RANGE\n");
        return;
    }
    if (engine->supplies < quality || engine->water < 2) {
        printf("ERR RESOURCE\n");
        return;
    }
    push_snapshot(engine);
    engine->supplies -= quality;
    engine->water -= 2;
    engine->day += 1;
    animal->photos += 1;
    if (quality > animal->best_quality) {
        animal->best_quality = quality;
    }
    int gain = (animal->points * quality) / (animal->rarity + 1) + quality * animal->rarity;
    animal->score += gain;
    printf("OK PHOTO id=%s quality=%d gain=%d supplies=%d photos=%d score=%d\n",
        animal->id, quality, gain, engine->supplies, animal->photos, animal->score);
}

void cmd_remove(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!engine->initialized) {
        printf("ERR STATE\n");
        return;
    }
    if (find_animal(engine, tokens[1]) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    push_snapshot(engine);
    remove_animal(engine, tokens[1]);
    engine->day += 1;
    printf("OK REMOVE id=%s animals=%d\n", tokens[1], engine->animal_count);
}
