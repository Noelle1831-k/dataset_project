#include "app.h"

const char *owner_label(const Game *game, int owner) {
    if (owner == NEUTRAL || owner < 0 || owner >= game->empire_count) {
        return "neutral";
    }
    return game->empires[owner].name;
}

Census census(const Game *game) {
    Census result;
    result.owned = 0;
    result.neutral = 0;
    result.water = 0;
    for (int i = 0; i < game->count; ++i) {
        const Territory *terr = &game->territories[i];
        if (terr->terrain == 4) {
            result.water += 1;
        } else if (terr->owner == NEUTRAL) {
            result.neutral += 1;
        } else {
            result.owned += 1;
        }
    }
    return result;
}

static void query_empire(const Game *game, const char *name) {
    if (!valid_empire_name(name)) {
        printf("ERR ARG\n");
        return;
    }
    int idx = find_empire(game, name);
    if (idx < 0) {
        printf("ERR EMPIRE\n");
        return;
    }
    printf("EMPIRE %s gold=%lld terr=%d troops=%d\n", game->empires[idx].name,
           game->empires[idx].gold, owned_count(game, idx), owned_troops(game, idx));
    for (int i = 0; i < game->count; ++i) {
        const Territory *terr = &game->territories[i];
        if (terr->owner != idx) {
            continue;
        }
        printf("T %d %s %d %d\n", terr->tid, terrain_name(terr->terrain), terr->troops,
               terr->income);
    }
}

static void query_terr(const Game *game, const char *text) {
    int tid = 0;
    if (!parse_int(text, &tid)) {
        printf("ERR ARG\n");
        return;
    }
    if (tid < 1 || tid > game->count) {
        printf("ERR TERR\n");
        return;
    }
    const Territory *terr = &game->territories[tid - 1];
    printf("TERR %d %s %s %d %d %d adj=%d\n", terr->tid, terrain_name(terr->terrain),
           owner_label(game, terr->owner), terr->troops, terr->income, terr->defense,
           terr->neighbor_count);
}

static void query_map(const Game *game) {
    Census info = census(game);
    printf("MAP terr=%d owned=%d neutral=%d water=%d\n", game->count, info.owned, info.neutral,
           info.water);
    for (int i = 0; i < game->count; ++i) {
        const Territory *terr = &game->territories[i];
        printf("T %d %s %s %d\n", terr->tid, terrain_name(terr->terrain),
               owner_label(game, terr->owner), terr->troops);
    }
}

void cmd_query(Game *game, char *args[], int argc) {
    if (argc < 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!game->ready) {
        printf("ERR INIT\n");
        return;
    }
    to_upper(args[0]);
    if (strcmp(args[0], "EMPIRE") == 0) {
        if (argc != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        query_empire(game, args[1]);
        return;
    }
    if (strcmp(args[0], "TERR") == 0) {
        if (argc != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        query_terr(game, args[1]);
        return;
    }
    if (strcmp(args[0], "MAP") == 0) {
        if (argc != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        query_map(game);
        return;
    }
    printf("ERR ARG\n");
}
