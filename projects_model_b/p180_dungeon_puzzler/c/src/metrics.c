#include "common.h"

void met_compute(const i64 *values, int n, Metrics *metrics) {
    memset(metrics, 0, sizeof(Metrics));
    metrics->count = (i64)n;
    if (n == 0) {
        return;
    }
    i64 total = 0;
    for (int i = 0; i < n; ++i) {
        total += values[i];
    }
    const int mid = n / 2;
    if (n % 2 == 1) {
        metrics->median = values[mid];
    } else {
        metrics->median = (values[mid - 1] + values[mid]) / 2;
    }
    const int p90 = ((n - 1) * 90) / 100;
    metrics->p90 = values[p90];
    metrics->mean_x100 = (total * 100) / (i64)n;
    metrics->maxv = values[n - 1];
    metrics->minv = values[0];
}

void met_render(const Metrics *metrics, char *out, size_t cap) {
    snprintf(out, cap,
             "METRIC count=%" PRId64 " mean_x100=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " max=%" PRId64 " min=%" PRId64,
             metrics->count, metrics->mean_x100, metrics->median, metrics->p90,
             metrics->maxv, metrics->minv);
}

void met_row(const Room *room, char *out, size_t cap) {
    snprintf(out, cap,
             "ROW id=%s tier=%" PRId64 " reward=%" PRId64 " state=%s hints=%" PRId64
             " payout=%" PRId64,
             room->id, room->tier, room->reward, dom_state_name(room->state),
             room->hints, room->payout);
}

int met_filter(const Room *rooms, int n, char *out, size_t cap) {
    size_t used = 0;
    int lines = 1;
    used = (size_t)snprintf(out, cap, "OK FILTER count=%d", n);
    for (int i = 0; i < n; ++i) {
        char row[160];
        if (used + 200 >= cap) {
            break;
        }
        met_row(&rooms[i], row, sizeof(row));
        used += (size_t)snprintf(out + used, cap - used, "\n%s", row);
        lines += 1;
    }
    return lines;
}

int met_stats(const GameState *game, char *out, size_t cap) {
    i64 solved = 0;
    i64 open_rooms = 0;
    i64 locked = 0;
    i64 values[MAX_ROOMS];
    int nvalues = 0;
    Metrics metrics;
    char metric_line[160];
    reg_counts(game, &solved, &open_rooms, &locked);
    for (int i = 0; i < game->nrooms; ++i) {
        if (game->rooms[i].state == ROOM_SOLVED) {
            values[nvalues] = game->rooms[i].payout;
            nvalues += 1;
        }
    }
    for (int i = 1; i < nvalues; ++i) {
        const i64 key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    met_compute(values, nvalues, &metrics);
    met_render(&metrics, metric_line, sizeof(metric_line));
    snprintf(out, cap,
             "OK STATS rooms=%d solved=%" PRId64 " open=%" PRId64 " locked=%" PRId64
             " score=%" PRId64 " turns=%" PRId64 " hp=%" PRId64 " maxhp=%" PRId64
             "\n%s",
             game->nrooms, solved, open_rooms, locked, game->score, game->turns,
             game->hp, game->maxhp, metric_line);
    return 2;
}
