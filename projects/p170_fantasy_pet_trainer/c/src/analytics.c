#include "app.h"

static int compare_ints(const void *first, const void *second) {
    int left = *(const int *)first;
    int right = *(const int *)second;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int median_value(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void summarize(Pet **pets, int count, char *out, size_t capacity) {
    if (count == 0) {
        snprintf(out, capacity, "STATS 0 0 0 0 0 -");
        return;
    }
    int scores[MAX_PETS];
    int total = 0;
    for (int i = 0; i < count; i += 1) {
        scores[i] = overall_score(pets[i]);
        total += scores[i];
    }
    int average = total / count;
    int median = median_value(scores, count);
    int maximum = scores[0];
    for (int i = 1; i < count; i += 1) {
        if (scores[i] > maximum) {
            maximum = scores[i];
        }
    }
    rank_pets(pets, count);
    snprintf(out, capacity, "STATS %d %d %d %d %d %s",
             count, total, average, median, maximum, pets[0]->pet_id);
}

int run_stats(Game *game, char args[][MAX_TOKEN], int nargs,
              char out[][MAX_LINE], int max_lines) {
    if (max_lines < 1) {
        return 0;
    }
    if (nargs != 1) {
        strcpy(out[0], "ERR SYNTAX");
        return 1;
    }
    char species[12];
    if (!parse_species(args[0], true, species)) {
        strcpy(out[0], "ERR SPECIES");
        return 1;
    }
    Pet *chosen[MAX_PETS];
    int count = select_pets(game, species, 0, false, chosen);
    summarize(chosen, count, out[0], MAX_LINE);
    return 1;
}
