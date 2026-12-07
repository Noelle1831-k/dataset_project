#include "app.h"

static int compare_record(const void *left, const void *right)
{
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->actions != b->actions) {
        return a->actions < b->actions ? -1 : 1;
    }
    if (a->level != b->level) {
        return a->level < b->level ? -1 : 1;
    }
    if (a->run != b->run) {
        return a->run < b->run ? -1 : 1;
    }
    return 0;
}

bool record_escape(State *state)
{
    for (int i = 0; i < state->record_count; i += 1) {
        if (state->records[i].run == state->core.run_id) {
            return false;
        }
    }
    if (state->record_count >= MAX_RECORDS) {
        return false;
    }
    Record *record = &state->records[state->record_count];
    record->run = state->core.run_id;
    record->level = state->core.level;
    record->moves = state->core.moves;
    record->slides = state->core.slides;
    record->actions = state->core.moves + state->core.slides;
    state->record_count += 1;
    return true;
}

void rank_records(const State *state, int top, char lines[][OUT_LEN],
                  int *line_count, int limit)
{
    Record ordered[MAX_RECORDS];
    int total = state->record_count;
    memcpy(ordered, state->records, sizeof(Record) * (size_t)total);
    qsort(ordered, (size_t)total, sizeof(Record), compare_record);
    int shown = total;
    if (shown > top) {
        shown = top;
    }
    int count = 0;
    if (count < limit) {
        snprintf(lines[count], OUT_LEN, "RANK total=%d shown=%d", total, shown);
        count += 1;
    }
    for (int i = 0; i < shown && count < limit; i += 1) {
        const Record *record = &ordered[i];
        snprintf(lines[count], OUT_LEN,
                 "%d run=%d level=%d actions=%d moves=%d slides=%d",
                 i + 1, record->run, record->level, record->actions,
                 record->moves, record->slides);
        count += 1;
    }
    *line_count = count;
}
