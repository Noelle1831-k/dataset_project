#include "app.h"

static int compare_rows(const void *left_pointer, const void *right_pointer) {
    const MeetingRow *left = (const MeetingRow *)left_pointer;
    const MeetingRow *right = (const MeetingRow *)right_pointer;
    if (left->date != right->date) {
        return right->date - left->date;
    }
    return strcmp(left->id, right->id);
}

int list_meetings(const Catalog *catalog, const char *scope, MeetingRow *rows, int max_rows) {
    int count = 0;
    for (int index = 0; index < catalog->count && count < max_rows; index += 1) {
        const Meeting *meeting = &catalog->meetings[index];
        const char *status = status_text(meeting);
        if (strcmp(scope, "ALL") != 0 && strcmp(scope, status) != 0) {
            continue;
        }
        MeetingRow *row = &rows[count];
        strncpy(row->id, meeting->id, sizeof(row->id) - 1);
        row->id[sizeof(row->id) - 1] = '\0';
        row->date = meeting->date;
        strncpy(row->status, status, sizeof(row->status) - 1);
        row->status[sizeof(row->status) - 1] = '\0';
        row->attendees = meeting->attendee_count;
        row->notes = meeting->note_count;
        long long minutes = 0;
        long long duration = 0;
        note_totals(meeting, &minutes, &duration);
        row->minutes = (int)minutes;
        row->duration = (int)duration;
        row->score = meeting_score(meeting);
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(MeetingRow), compare_rows);
    return count;
}

int filter_dates(const Catalog *catalog, int date_from, int date_to, int *indices, int max_indices) {
    int count = 0;
    for (int index = 0; index < catalog->count && count < max_indices; index += 1) {
        const Meeting *meeting = &catalog->meetings[index];
        if (meeting->date >= date_from && meeting->date <= date_to) {
            indices[count] = index;
            count += 1;
        }
    }
    return count;
}
