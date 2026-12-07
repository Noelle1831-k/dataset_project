#include "app.h"

static void copy_text(char *destination, const char *source, size_t capacity) {
    if (capacity == 0) {
        return;
    }
    strncpy(destination, source, capacity - 1);
    destination[capacity - 1] = '\0';
}

void catalog_init(Catalog *catalog) {
    catalog->count = 0;
}

Meeting *find_meeting(Catalog *catalog, const char *meeting_id) {
    for (int index = 0; index < catalog->count; index += 1) {
        if (strcmp(catalog->meetings[index].id, meeting_id) == 0) {
            return &catalog->meetings[index];
        }
    }
    return NULL;
}

Meeting *create_meeting(Catalog *catalog, const char *meeting_id, int date, const char *title) {
    Meeting *meeting = &catalog->meetings[catalog->count];
    copy_text(meeting->id, meeting_id, sizeof(meeting->id));
    meeting->date = date;
    copy_text(meeting->title, title, sizeof(meeting->title));
    meeting->closed = 0;
    meeting->attendee_count = 0;
    meeting->note_count = 0;
    catalog->count += 1;
    return meeting;
}

long long attendee_total(const Meeting *meeting) {
    long long total = 0;
    for (int index = 0; index < meeting->attendee_count; index += 1) {
        total += meeting->attendees[index].weight;
    }
    return total;
}

void note_totals(const Meeting *meeting, long long *minutes, long long *duration) {
    *minutes = 0;
    *duration = 0;
    for (int index = 0; index < meeting->note_count; index += 1) {
        *minutes += meeting->notes[index].minutes;
        *duration += meeting->notes[index].duration;
    }
}

const char *status_text(const Meeting *meeting) {
    if (meeting->closed) {
        return "CLOSED";
    }
    return "OPEN";
}
