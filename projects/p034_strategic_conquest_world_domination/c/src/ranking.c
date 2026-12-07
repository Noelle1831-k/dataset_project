#include "app.h"

int owner_totals(Game *game, const char *owner, OwnerTotals *out) {
    Faction *faction = get_faction(game, owner);
    if (faction == NULL) {
        out->valid = 0;
        return 0;
    }
    int defense = 0;
    for (int index = 0; index < REGION_COUNT; index++) {
        if (strcmp(game->regions[index].owner, owner) == 0) {
            defense += game->regions[index].defense;
        }
    }
    out->valid = 1;
    snprintf(out->owner, sizeof(out->owner), "%s", owner);
    out->gold = faction->gold;
    out->territories = faction->territories;
    out->troops = faction->troops;
    out->income = faction->income;
    out->defense = defense;
    out->score = faction->territories * 120 + faction->troops * 3 + faction->income * 9 +
        defense * 2 + faction->gold / 2;
    return 1;
}

static int outranks(const OwnerTotals *left, const OwnerTotals *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->territories != right->territories) {
        return left->territories > right->territories;
    }
    return strcmp(left->owner, right->owner) < 0;
}

int ranked_owners(Game *game, OwnerTotals *rows) {
    const char owners[OWNER_COUNT][OWNER_LEN] = {"P1", "A1", "A2"};
    int count = 0;
    for (int index = 0; index < OWNER_COUNT; index++) {
        if (owner_totals(game, owners[index], &rows[count])) {
            count++;
        }
    }
    for (int right = 1; right < count; right++) {
        int cursor = right;
        while (cursor > 0 && outranks(&rows[cursor], &rows[cursor - 1])) {
            OwnerTotals swap = rows[cursor];
            rows[cursor] = rows[cursor - 1];
            rows[cursor - 1] = swap;
            cursor--;
        }
    }
    return count;
}

int ranking_lines(Game *game, int limit, char lines[][LINE_LEN], int max_lines) {
    OwnerTotals rows[OWNER_COUNT];
    int count = ranked_owners(game, rows);
    if (max_lines < 1) {
        return 0;
    }
    int produced = 0;
    snprintf(lines[produced], LINE_LEN, "RANK count=%d", count);
    produced++;
    int position = 1;
    for (int index = 0; index < count && position <= limit && produced < max_lines; index++) {
        snprintf(lines[produced], LINE_LEN,
                 "R pos=%d owner=%s score=%d territories=%d troops=%d",
                 position, rows[index].owner, rows[index].score, rows[index].territories, rows[index].troops);
        produced++;
        position++;
    }
    return produced;
}

int score_line(char *out, size_t capacity, Game *game, const char *owner) {
    OwnerTotals row;
    if (!owner_totals(game, owner, &row)) {
        return 0;
    }
    snprintf(out, capacity, "EVAL owner=%s score=%d territories=%d troops=%d income=%d gold=%d",
             owner, row.score, row.territories, row.troops, row.income, row.gold);
    return 1;
}
