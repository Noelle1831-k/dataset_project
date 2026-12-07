#include "app.h"

typedef struct {
    int idx;
    int terr;
    int troops;
    long long gold;
    char name[16];
} RankEntry;

static int compare_rank(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->terr != b->terr) {
        return a->terr > b->terr ? -1 : 1;
    }
    if (a->troops != b->troops) {
        return a->troops > b->troops ? -1 : 1;
    }
    if (a->gold != b->gold) {
        return a->gold > b->gold ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

void cmd_rank(Game *game, char *args[], int argc) {
    (void)args;
    if (argc != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!game->ready) {
        printf("ERR INIT\n");
        return;
    }
    RankEntry entries[MAX_EMPIRES];
    int count = game->empire_count;
    for (int i = 0; i < count; ++i) {
        entries[i].idx = i;
        entries[i].terr = owned_count(game, i);
        entries[i].troops = owned_troops(game, i);
        entries[i].gold = game->empires[i].gold;
        strncpy(entries[i].name, game->empires[i].name, 15);
        entries[i].name[15] = '\0';
    }
    qsort(entries, (size_t)count, sizeof(RankEntry), compare_rank);
    printf("RANK %d\n", count);
    for (int i = 0; i < count; ++i) {
        printf("R %d %s %d %d %lld\n", i + 1, entries[i].name, entries[i].terr,
               entries[i].troops, entries[i].gold);
    }
}
