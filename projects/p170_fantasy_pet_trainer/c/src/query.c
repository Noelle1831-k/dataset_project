#include "app.h"

void format_pet(const Pet *pet, char *out, size_t capacity) {
    int score = overall_score(pet);
    snprintf(out, capacity, "PET %s %s %d %d %d %d %d %d %d %d %d %d",
             pet->pet_id, pet->species, pet->power, pet->speed, pet->wisdom,
             pet->fly, pet->race, pet->battle, pet->energy, pet->wins,
             pet->losses, score);
}

int select_pets(Game *game, const char *species, int minimum,
                bool use_minimum, Pet **chosen) {
    Pet *items[MAX_PETS];
    int total = game_collect(game, items);
    int count = 0;
    for (int i = 0; i < total; i += 1) {
        Pet *pet = items[i];
        if (strcmp(species, "all") != 0 && strcmp(pet->species, species) != 0) {
            continue;
        }
        if (use_minimum && overall_score(pet) < minimum) {
            continue;
        }
        chosen[count] = pet;
        count += 1;
    }
    rank_pets(chosen, count);
    return count;
}

int run_query(Game *game, char args[][MAX_TOKEN], int nargs,
              char out[][MAX_LINE], int max_lines) {
    if (max_lines < 1) {
        return 0;
    }
    if (nargs < 1 || nargs > 2) {
        strcpy(out[0], "ERR SYNTAX");
        return 1;
    }
    char species[12];
    if (!parse_species(args[0], true, species)) {
        strcpy(out[0], "ERR SPECIES");
        return 1;
    }
    bool use_minimum = nargs == 2;
    int minimum = 0;
    if (use_minimum && !parse_integer(args[1], -100000, 100000, &minimum)) {
        strcpy(out[0], "ERR RANGE");
        return 1;
    }
    Pet *chosen[MAX_PETS];
    int count = select_pets(game, species, minimum, use_minimum, chosen);
    int written = 0;
    snprintf(out[0], MAX_LINE, "COUNT %d", count);
    written = 1;
    for (int i = 0; i < count && written < max_lines; i += 1) {
        format_pet(chosen[i], out[written], MAX_LINE);
        written += 1;
    }
    return written;
}
