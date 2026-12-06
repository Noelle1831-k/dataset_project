#include "app.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int compare_shot_ptr(const void *left, const void *right) {
    const Shot *a = *(const Shot *const *)left;
    const Shot *b = *(const Shot *const *)right;
    if (a->distance < b->distance) {
        return -1;
    }
    if (a->distance > b->distance) {
        return 1;
    }
    return strcmp(a->id, b->id);
}

int query_list(Store *store, const char *player, int status) {
    Shot *chosen[APP_MAX_SHOTS];
    int count = 0;
    int index = 0;
    while (index < APP_MAX_SHOTS) {
        Shot *shot = &store->shots[index];
        if (shot->used) {
            bool player_match = strcmp(player, "*") == 0 || strcmp(shot->player, player) == 0;
            bool made_match = status == 0 || (status == 1 && shot->made == 1) ||
                              (status == 2 && shot->made == 0);
            if (player_match && made_match) {
                chosen[count] = shot;
                count += 1;
            }
        }
        index += 1;
    }
    qsort(chosen, (size_t)count, sizeof(chosen[0]), compare_shot_ptr);
    int position = 0;
    while (position < count) {
        const Shot *shot = chosen[position];
        printf("SHOT %s %s %s %d %d\n", shot->id, shot->player, type_name(shot->type),
               shot->distance, shot->made);
        position += 1;
    }
    printf("TOTAL %d\n", count);
    return count;
}
