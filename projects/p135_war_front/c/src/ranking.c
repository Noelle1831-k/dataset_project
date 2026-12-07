#include "app.h"

void print_top(const World *world, int k) {
    const Sector *order[SECTOR_COUNT];
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        order[i] = &world->sectors[i];
    }
    for (int i = 1; i < SECTOR_COUNT; ++i) {
        const Sector *key = order[i];
        int key_power = power_of(key);
        int j = i - 1;
        while (j >= 0) {
            int other_power = power_of(order[j]);
            bool ahead = other_power < key_power;
            if (other_power == key_power) {
                ahead = order[j]->id > key->id;
            }
            if (!ahead) {
                break;
            }
            order[j + 1] = order[j];
            j -= 1;
        }
        order[j + 1] = key;
    }
    int limit = k;
    if (limit > SECTOR_COUNT) {
        limit = SECTOR_COUNT;
    }
    for (int pos = 1; pos <= limit; ++pos) {
        const Sector *sec = order[pos - 1];
        printf("RANK %d %d %d %s\n", pos, sec->id, power_of(sec), status_of(sec));
    }
    printf("END RANK %d\n", limit);
}
