#include "app.h"

void add_pet(Game *game, char args[][MAX_TOKEN], int nargs,
             char *out, size_t capacity) {
    if (nargs != 5) {
        snprintf(out, capacity, "ERR SYNTAX");
        return;
    }
    char pet_id[17];
    if (!parse_id(args[0], pet_id)) {
        snprintf(out, capacity, "ERR ID");
        return;
    }
    if (!game_has_room(game)) {
        snprintf(out, capacity, "ERR RANGE");
        return;
    }
    if (game_find(game, pet_id) != NULL) {
        snprintf(out, capacity, "ERR DUPLICATE");
        return;
    }
    char species[12];
    if (!parse_species(args[1], false, species)) {
        snprintf(out, capacity, "ERR SPECIES");
        return;
    }
    int power = 0;
    int speed = 0;
    int wisdom = 0;
    if (!parse_integer(args[2], 1, 100, &power) ||
        !parse_integer(args[3], 1, 100, &speed) ||
        !parse_integer(args[4], 1, 100, &wisdom)) {
        snprintf(out, capacity, "ERR RANGE");
        return;
    }
    history_record(game);
    Pet *pet = game_new(game);
    if (pet == NULL) {
        snprintf(out, capacity, "ERR RANGE");
        return;
    }
    strcpy(pet->pet_id, pet_id);
    strcpy(pet->species, species);
    pet->power = power;
    pet->speed = speed;
    pet->wisdom = wisdom;
    pet->energy = 100;
    snprintf(out, capacity, "OK ADD %s", pet_id);
}

void train_pet(Game *game, char args[][MAX_TOKEN], int nargs,
               char *out, size_t capacity) {
    if (nargs != 3) {
        snprintf(out, capacity, "ERR SYNTAX");
        return;
    }
    char pet_id[17];
    if (!parse_id(args[0], pet_id)) {
        snprintf(out, capacity, "ERR ID");
        return;
    }
    Pet *pet = game_find(game, pet_id);
    if (pet == NULL) {
        snprintf(out, capacity, "ERR UNKNOWN_PET");
        return;
    }
    char skill[8];
    if (!parse_skill(args[1], skill)) {
        snprintf(out, capacity, "ERR SKILL");
        return;
    }
    int amount = 0;
    if (!parse_integer(args[2], 1, 20, &amount)) {
        snprintf(out, capacity, "ERR RANGE");
        return;
    }
    int cost = 2 * amount;
    if (pet->energy < cost) {
        snprintf(out, capacity, "ERR ENERGY");
        return;
    }
    history_record(game);
    pet->energy -= cost;
    if (strcmp(skill, "fly") == 0) {
        pet->fly += amount;
    } else if (strcmp(skill, "race") == 0) {
        pet->race += amount;
    } else {
        pet->battle += amount;
    }
    int value = strcmp(skill, "fly") == 0 ? pet->fly :
        (strcmp(skill, "race") == 0 ? pet->race : pet->battle);
    snprintf(out, capacity, "OK TRAIN %s %s %d %d", pet_id, skill, value, pet->energy);
}

void run_contest(Game *game, char args[][MAX_TOKEN], int nargs,
                 char *out, size_t capacity) {
    if (nargs != 3) {
        snprintf(out, capacity, "ERR SYNTAX");
        return;
    }
    const char *mode = args[0];
    if (strcmp(mode, "fly") != 0 && strcmp(mode, "race") != 0 &&
        strcmp(mode, "battle") != 0) {
        snprintf(out, capacity, "ERR ARG");
        return;
    }
    char first_id[17];
    char second_id[17];
    if (!parse_id(args[1], first_id) || !parse_id(args[2], second_id)) {
        snprintf(out, capacity, "ERR ID");
        return;
    }
    if (strcmp(first_id, second_id) == 0) {
        snprintf(out, capacity, "ERR SAME_PET");
        return;
    }
    Pet *first = game_find(game, first_id);
    Pet *second = game_find(game, second_id);
    if (first == NULL || second == NULL) {
        snprintf(out, capacity, "ERR UNKNOWN_PET");
        return;
    }
    if (first->energy < 8 || second->energy < 8) {
        snprintf(out, capacity, "ERR ENERGY");
        return;
    }
    history_record(game);
    char winner_id[17];
    char loser_id[17];
    int first_score = 0;
    int second_score = 0;
    contest_winner(first, second, mode, winner_id, loser_id,
                   &first_score, &second_score);
    Pet *winner = game_find(game, winner_id);
    Pet *loser = game_find(game, loser_id);
    winner->wins += 1;
    loser->losses += 1;
    winner->energy -= 8;
    loser->energy -= 8;
    snprintf(out, capacity, "OK CONTEST %s %s %d %d",
             mode, winner_id, first_score, second_score);
}

void run_tournament(Game *game, char args[][MAX_TOKEN], int nargs,
                    char *out, size_t capacity) {
    if (nargs != 1) {
        snprintf(out, capacity, "ERR SYNTAX");
        return;
    }
    char species[12];
    if (!parse_species(args[0], false, species)) {
        snprintf(out, capacity, "ERR SPECIES");
        return;
    }
    Pet *all[MAX_PETS];
    int total = game_collect(game, all);
    bool exists = false;
    Pet *contenders[MAX_PETS];
    int count = 0;
    for (int i = 0; i < total; i += 1) {
        if (strcmp(all[i]->species, species) == 0) {
            exists = true;
            if (all[i]->energy >= 10) {
                contenders[count] = all[i];
                count += 1;
            }
        }
    }
    if (count == 0) {
        snprintf(out, capacity, "%s", exists ? "ERR ENERGY" : "ERR EMPTY");
        return;
    }
    history_record(game);
    rank_pets(contenders, count);
    Pet *winner = contenders[0];
    winner->wins += 3;
    for (int i = 1; i < count; i += 1) {
        contenders[i]->losses += 1;
    }
    for (int i = 0; i < count; i += 1) {
        contenders[i]->energy -= 10;
    }
    snprintf(out, capacity, "OK TOURNAMENT %s %s %d %d",
             species, winner->pet_id, count, overall_score(winner));
}
