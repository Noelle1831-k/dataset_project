#include "app.h"

long long threat_score(const Entity *entity) {
    return (long long)entity->hp * entity->atk + entity->gold;
}

static int compare_rank(const void *left, const void *right) {
    Entity *first = *(Entity * const *)left;
    Entity *second = *(Entity * const *)right;
    long long first_score = threat_score(first);
    long long second_score = threat_score(second);
    if (first_score > second_score) {
        return -1;
    }
    if (first_score < second_score) {
        return 1;
    }
    return strcmp(first->id, second->id);
}

void top_monsters(Game *game, int amount) {
    Entity *selected[MAX_ENTITIES];
    int total = sorted_entities(game, 'M', 1, selected);
    qsort(selected, (size_t)total, sizeof(Entity *), compare_rank);
    int shown = total < amount ? total : amount;
    for (int i = 0; i < shown; i += 1) {
        printf("RANK %d %s %lld\n", i + 1, selected[i]->id,
               threat_score(selected[i]));
    }
    printf("END %d\n", shown);
}
