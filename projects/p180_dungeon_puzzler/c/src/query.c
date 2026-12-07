#include "app.h"

static int matches(const Puzzle *puzzle, int roomFilter, const char *kindFilter, int minDiff) {
    if (puzzle->difficulty < minDiff) {
        return 0;
    }
    if (roomFilter != 0 && puzzle->room != roomFilter) {
        return 0;
    }
    if (strcmp(kindFilter, "ALL") != 0 && strcmp(puzzle->kind, kindFilter) != 0) {
        return 0;
    }
    return 1;
}

void do_query(Store *store, char **tok, int ntok) {
    int roomFilter = 0;
    int minDiff = 0;
    int i;
    int shown = 0;
    char kindFilter[10];
    if (!store->ready) {
        printf("ERR INIT\n");
        return;
    }
    if (ntok < 3 || ntok > 4) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(tok[1], "ALL") != 0) {
        if (!parse_room(tok[1], store->rooms, &roomFilter)) {
            printf("ERR RANGE\n");
            return;
        }
    }
    strncpy(kindFilter, tok[2], sizeof(kindFilter) - 1);
    kindFilter[sizeof(kindFilter) - 1] = '\0';
    if (strcmp(tok[2], "ALL") != 0) {
        if (!kind_valid(tok[2])) {
            printf("ERR KIND\n");
            return;
        }
    }
    if (ntok == 4) {
        if (!parse_int_range(tok[3], 0, 100, &minDiff)) {
            printf("ERR RANGE\n");
            return;
        }
    }
    for (i = 0; i < store->count; i += 1) {
        if (matches(&store->items[i], roomFilter, kindFilter, minDiff)) {
            shown += 1;
        }
    }
    printf("COUNT %d\n", shown);
    for (i = 0; i < store->count; i += 1) {
        const Puzzle *puzzle = &store->items[i];
        if (!matches(puzzle, roomFilter, kindFilter, minDiff)) {
            continue;
        }
        printf("PUZZLE %d %d %s %d %d %d %d\n", puzzle->pid, puzzle->room, puzzle->kind,
               puzzle->difficulty, puzzle->reward, puzzle->hints, puzzle->solved);
    }
    printf("END %d\n", shown);
}
