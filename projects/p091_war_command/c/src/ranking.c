#include "app.h"

static int compare_units(const void *left_ptr, const void *right_ptr)
{
    const Unit *left = *(const Unit **)left_ptr;
    const Unit *right = *(const Unit **)right_ptr;
    long long left_power = unit_power(left);
    long long right_power = unit_power(right);
    if (left_power != right_power) {
        return left_power > right_power ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void rank_units(const State *state, long long limit, int filtered,
                const char *terr_name, OutBuf *out)
{
    if (!state->inited) {
        out_emit(out, err_line("NOT_INIT"));
        return;
    }
    if (filtered && !terr_exists(state, terr_name)) {
        out_emit(out, err_line("NO_TERR"));
        return;
    }
    const Unit *pool[MAX_UNITS];
    int count = query_collect(state, filtered, terr_name, pool);
    qsort(pool, (size_t)count, sizeof(pool[0]), compare_units);
    long long shown = limit < count ? limit : (long long)count;
    out_format(out, "RANK %lld", shown);
    for (long long index = 0; index < shown; index += 1) {
        const Unit *unit = pool[index];
        out_format(out, "%lld %s %s %lld %lld %s",
                   index + 1, unit->id, unit->type,
                   unit->count, unit_power(unit), unit->terr);
    }
}
