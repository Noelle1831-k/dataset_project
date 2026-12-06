#include "app.h"

void cmd_list(const Store *store, Token *args, int argc) {
    if (argc < 2 || argc > 3) {
        printf("ERR ARG\n");
        return;
    }
    const char *kind_filter = args[0];
    const char *habitat_filter = args[1];
    if (strcmp(kind_filter, "ALL") != 0 && !is_kind(kind_filter)) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (strcmp(habitat_filter, "ALL") != 0 && !is_habitat(habitat_filter)) {
        printf("ERR DOMAIN\n");
        return;
    }
    long long threshold = 0;
    if (argc == 3) {
        if (!parse_integer(args[2], &threshold)) {
            printf("ERR ARG\n");
            return;
        }
        if (threshold < 0 || threshold > 100) {
            printf("ERR DOMAIN\n");
            return;
        }
    }
    int emitted = 0;
    for (int i = 0; i < store->size; i += 1) {
        const Entity *entity = &store->items[i];
        if (strcmp(kind_filter, "ALL") != 0 &&
            strcmp(entity->kind, kind_filter) != 0) {
            continue;
        }
        if (strcmp(habitat_filter, "ALL") != 0 &&
            strcmp(entity->habitat, habitat_filter) != 0) {
            continue;
        }
        if (entity->rarity < threshold) {
            continue;
        }
        printf("%d|%s|%s|%d|%d|%s\n", entity->id, entity->kind,
               entity->habitat, entity->rarity, entity->count, entity->name);
        emitted += 1;
    }
    printf("END %d\n", emitted);
}
