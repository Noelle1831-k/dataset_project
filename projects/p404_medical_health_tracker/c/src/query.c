#include "app.h"

static int compare_records(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->date != b->date) {
        return a->date < b->date ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

int range_collect(const State *state, long long start, long long end,
                  Record *out) {
    int index = 0;
    int count = 0;
    for (index = 0; index < state->count; ++index) {
        const Record *record = &state->records[index];
        if (record->date < start || record->date > end) {
            continue;
        }
        out[count] = *record;
        count += 1;
    }
    return count;
}

void cmd_list(State *state, char **args, int argc) {
    long long start = 0;
    long long end = 0;
    int count = 0;
    int index = 0;
    Record rows[MAX_RECORDS];
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_date(args[0], &start) || !parse_date(args[1], &end)) {
        printf("ERR DATE\n");
        return;
    }
    if (start > end) {
        printf("ERR RANGE\n");
        return;
    }
    count = range_collect(state, start, end, rows);
    qsort(rows, (size_t)count, sizeof(Record), compare_records);
    printf("LIST %d\n", count);
    for (index = 0; index < count; ++index) {
        const Record *record = &rows[index];
        printf("REC %lld %lld %lld %lld %lld %lld %d\n",
               record->id, record->date, record->steps, record->sleep,
               record->calories, record->stress, record_score(record));
    }
}
