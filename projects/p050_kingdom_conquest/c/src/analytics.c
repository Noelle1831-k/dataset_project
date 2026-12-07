#include "app.h"

static int sort_values(int *values, int count) {
    int i;
    int j;
    for (i = 1; i < count; i += 1) {
        int pivot = values[i];
        j = i - 1;
        while (j >= 0 && values[j] > pivot) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = pivot;
    }
    return count;
}

int mean_defense(Kingdom *k) {
    int total = 0;
    int count = 0;
    int index;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        if (!k->targets[index].conquered) {
            total += k->targets[index].defense;
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

int median_defense(Kingdom *k) {
    int values[TARGET_COUNT];
    int count = 0;
    int index;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        if (!k->targets[index].conquered) {
            values[count] = k->targets[index].defense;
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    sort_values(values, count);
    return values[(count - 1) / 2];
}

void analytics_stats(Kingdom *k) {
    printf("STATS tick=%d buildings=%d army=%d power=%d defense=%d",
           k->tick, building_total(k), army_total(k),
           combat_power(k), wall_defense(k));
    printf(" gold=%d food=%d wood=%d conquered=%d mean_def=%d median_def=%d\n",
           k->gold, k->food, k->wood, conquered_total(k),
           mean_defense(k), median_defense(k));
}
