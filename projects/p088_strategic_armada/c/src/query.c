#include "app.h"

bool matches_sector(const Ship *ship, int sector) {
    if (sector < 0) {
        return true;
    }
    return ship->sector == sector;
}

int select_ships(Armada *state, int sector, Ship *out) {
    Ship scratch[MAX_SHIPS];
    int count = ordered_ships(state, scratch);
    int kept = 0;
    for (int i = 0; i < count; i += 1) {
        if (!matches_sector(&scratch[i], sector)) {
            continue;
        }
        out[kept] = scratch[i];
        kept += 1;
    }
    return kept;
}

void cmd_query(Armada *state, Args *args) {
    if (args->argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int sector = 0;
    if (!parse_sector(args->argv[0], &sector)) {
        printf("ERR RANGE\n");
        return;
    }
    Ship selected[MAX_SHIPS];
    int count = select_ships(state, sector, selected);
    if (sector < 0) {
        printf("OK QUERY * n=%d\n", count);
    } else {
        printf("OK QUERY %d n=%d\n", sector, count);
    }
    char line[128];
    for (int i = 0; i < count; i += 1) {
        format_ship_line(&selected[i], line, sizeof(line));
        printf("%s\n", line);
    }
}
