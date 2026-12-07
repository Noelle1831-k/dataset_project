#include "app.h"

int overall_score(const Pet *pet) {
    int skill_total = pet->fly + pet->race + pet->battle;
    int base = 2 * skill_total + 3 * pet->power + 2 * pet->speed + 2 * pet->wisdom;
    return base + 8 * pet->wins - 4 * pet->losses;
}

int contest_score(const Pet *pet, const char *mode) {
    int common = 3 * pet->wins - 2 * pet->losses + pet->energy / 10;
    if (strcmp(mode, "fly") == 0) {
        return 4 * pet->fly + 2 * pet->wisdom + pet->speed + common;
    }
    if (strcmp(mode, "race") == 0) {
        return 4 * pet->race + 2 * pet->speed + pet->power + common;
    }
    return 4 * pet->battle + 2 * pet->power + pet->wisdom + common;
}

static bool comes_before(const Pet *first, const Pet *second) {
    int first_score = overall_score(first);
    int second_score = overall_score(second);
    if (first_score != second_score) {
        return first_score > second_score;
    }
    return strcmp(first->pet_id, second->pet_id) < 0;
}

void rank_pets(Pet **items, int count) {
    for (int i = 1; i < count; i += 1) {
        Pet *key = items[i];
        int position = i - 1;
        while (position >= 0 && comes_before(key, items[position])) {
            items[position + 1] = items[position];
            position -= 1;
        }
        items[position + 1] = key;
    }
}

void contest_winner(const Pet *first, const Pet *second, const char *mode,
                    char *winner_id, char *loser_id,
                    int *first_score, int *second_score) {
    *first_score = contest_score(first, mode);
    *second_score = contest_score(second, mode);
    if (*first_score > *second_score) {
        strcpy(winner_id, first->pet_id);
        strcpy(loser_id, second->pet_id);
    } else if (*second_score > *first_score) {
        strcpy(winner_id, second->pet_id);
        strcpy(loser_id, first->pet_id);
    } else if (strcmp(first->pet_id, second->pet_id) < 0) {
        strcpy(winner_id, first->pet_id);
        strcpy(loser_id, second->pet_id);
    } else {
        strcpy(winner_id, second->pet_id);
        strcpy(loser_id, first->pet_id);
    }
}
