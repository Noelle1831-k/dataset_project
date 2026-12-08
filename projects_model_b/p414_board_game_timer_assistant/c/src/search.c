#include "common.h"

int srch_match(const Timer *timer, const char *phase, const char *state,
               int band)
{
    if (phase[0] != '\0' && strcmp(timer->phase, phase) != 0) {
        return 0;
    }
    if (state[0] != '\0' &&
        strcmp(dom_state_name(timer->state), state) != 0) {
        return 0;
    }
    if (band == 1 && !timer->flagged) {
        return 0;
    }
    if (band == 0 && timer->flagged) {
        return 0;
    }
    return 1;
}

int srch_select(const Timer *items, int count, const char *phase,
                const char *state, int band, Timer *rows, int cap)
{
    int matched = 0;
    for (int index = 0; index < count; index += 1) {
        if (srch_match(&items[index], phase, state, band)) {
            if (matched < cap) {
                rows[matched] = items[index];
            }
            matched += 1;
        }
    }
    return matched < cap ? matched : cap;
}

static int by_topk(const void *left, const void *right)
{
    const Timer *first = (const Timer *)left;
    const Timer *second = (const Timer *)right;
    int64_t first_left = dom_remaining(first);
    int64_t second_left = dom_remaining(second);
    if (first_left != second_left) {
        return first_left > second_left ? -1 : 1;
    }
    if (first->turns != second->turns) {
        return first->turns > second->turns ? -1 : 1;
    }
    return strcmp(first->ident, second->ident);
}

int srch_topk(const Timer *items, int count, int64_t limit, const char *phase,
              Timer *rows, int cap)
{
    Timer pool[MAX_TIMERS];
    int pool_size = 0;
    int keep;
    for (int index = 0; index < count; index += 1) {
        if (phase[0] == '\0' || strcmp(items[index].phase, phase) == 0) {
            pool[pool_size] = items[index];
            pool_size += 1;
        }
    }
    qsort(pool, (size_t)pool_size, sizeof(Timer), by_topk);
    keep = (int)limit;
    if (keep > pool_size) {
        keep = pool_size;
    }
    if (keep > cap) {
        keep = cap;
    }
    for (int index = 0; index < keep; index += 1) {
        rows[index] = pool[index];
    }
    return keep;
}
