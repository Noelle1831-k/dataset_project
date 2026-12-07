#include "app.h"

typedef struct {
    char id[ID_CAP];
    long long power;
} RankEntry;

static int compare_rank(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->power != b->power) {
        return a->power > b->power ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void run_top(GameState *state, int argc, char *args[], char *out, size_t cap) {
    if (!state->initialized) {
        app_fail(out, "E_STATE");
        return;
    }
    long long limit = 0;
    if (argc != 1 || !parse_integer(args[0], 0, 100, &limit)) {
        app_fail(out, "E_ARGS");
        return;
    }
    RankEntry ranked[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < state->unit_count; ++i) {
        Unit *unit = &state->units[i];
        if (!unit_is_active(unit)) {
            continue;
        }
        strncpy(ranked[count].id, unit->id, ID_CAP - 1);
        ranked[count].id[ID_CAP - 1] = '\0';
        ranked[count].power = unit_power(unit);
        count += 1;
    }
    qsort(ranked, (size_t)count, sizeof(RankEntry), compare_rank);
    int shown = count;
    if ((long long)shown > limit) {
        shown = (int)limit;
    }
    size_t used = 0;
    out[0] = '\0';
    append_str(out, cap, &used, "TOP ");
    append_int(out, cap, &used, limit);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, shown);
    for (int i = 0; i < shown; ++i) {
        append_str(out, cap, &used, "\nRANK ");
        append_int(out, cap, &used, i + 1);
        append_str(out, cap, &used, " ");
        append_str(out, cap, &used, ranked[i].id);
        append_str(out, cap, &used, " ");
        append_int(out, cap, &used, ranked[i].power);
    }
}
