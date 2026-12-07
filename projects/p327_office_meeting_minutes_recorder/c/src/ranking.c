#include "app.h"

long long meeting_score(const Meeting *meeting) {
    long long weight_sum = attendee_total(meeting);
    long long minutes = 0;
    long long duration = 0;
    note_totals(meeting, &minutes, &duration);
    return weight_sum * 100 + minutes * 10 + duration;
}

static int compare_ranks(const void *left_pointer, const void *right_pointer) {
    const RankRow *left = (const RankRow *)left_pointer;
    const RankRow *right = (const RankRow *)right_pointer;
    if (left->score != right->score) {
        if (left->score > right->score) {
            return -1;
        }
        return 1;
    }
    if (left->date != right->date) {
        return left->date - right->date;
    }
    return strcmp(left->id, right->id);
}

int rank_rows(const Catalog *catalog, RankRow *rows, int max_rows) {
    int count = 0;
    for (int index = 0; index < catalog->count && count < max_rows; index += 1) {
        const Meeting *meeting = &catalog->meetings[index];
        RankRow *row = &rows[count];
        strncpy(row->id, meeting->id, sizeof(row->id) - 1);
        row->id[sizeof(row->id) - 1] = '\0';
        row->date = meeting->date;
        row->score = meeting_score(meeting);
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_ranks);
    return count;
}

int top_meetings(const Catalog *catalog, int limit, RankRow *rows, int max_rows) {
    int count = rank_rows(catalog, rows, max_rows);
    if (limit <= 0) {
        return 0;
    }
    if (limit < count) {
        return limit;
    }
    return count;
}
