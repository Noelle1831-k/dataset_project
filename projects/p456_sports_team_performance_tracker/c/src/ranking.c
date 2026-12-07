#include "app.h"

bool rank_before(const RankRow *left, const RankRow *right) {
    if (left->rating != right->rating) {
        return left->rating > right->rating;
    }
    if (left->goals != right->goals) {
        return left->goals > right->goals;
    }
    if (left->mean_poss != right->mean_poss) {
        return left->mean_poss > right->mean_poss;
    }
    return strcmp(left->tid, right->tid) < 0;
}

void rank_insert(RankRow *rows, int *count, const RankRow *row) {
    int cursor = 0;
    while (cursor < *count && !rank_before(row, &rows[cursor])) {
        cursor += 1;
    }
    for (int i = *count; i > cursor; i -= 1) {
        rows[i] = rows[i - 1];
    }
    rows[cursor] = *row;
    *count += 1;
}

int build_rows(Store *st, RankRow *rows, int cap) {
    int count = 0;
    for (int i = 0; i < st->team_total; i += 1) {
        Team *team = &st->teams[i];
        if (!team->active) {
            continue;
        }
        Stats stats = aggregate(st, team->tid);
        if (count >= cap) {
            break;
        }
        snprintf(rows[count].tid, sizeof(rows[count].tid), "%s", team->tid);
        rows[count].rating = stats.rating;
        rows[count].goals = stats.goals;
        rows[count].mean_poss = stats.mean_poss;
        count += 1;
    }
    return count;
}

void cmd_rank(Store *st, const Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR USAGE\n");
        return;
    }
    long long value = 0;
    if (!parse_int(tokens->tokens[1], &value)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (value < 1 || value > 1000) {
        printf("ERR BAD_ARG\n");
        return;
    }
    RankRow rows[MAX_TEAMS];
    RankRow ordered[MAX_TEAMS];
    int count = build_rows(st, rows, MAX_TEAMS);
    int ordered_count = 0;
    for (int i = 0; i < count; i += 1) {
        rank_insert(ordered, &ordered_count, &rows[i]);
    }
    int take = (int)value;
    if (take > ordered_count) {
        take = ordered_count;
    }
    if (take <= 0) {
        printf("OK RANK EMPTY\n");
        return;
    }
    for (int i = 0; i < take; i += 1) {
        printf("RANK %d %s %d\n", i + 1, ordered[i].tid, ordered[i].rating);
    }
}
