#include "app.h"

static void reset_result(MutationResult *result) {
    result->err[0] = '\0';
    result->created = 0;
    result->count = 0;
    result->score = 0;
}

void set_meeting(Catalog *catalog, const char *meeting_id, int date, const char *title, MutationResult *result) {
    reset_result(result);
    Meeting *existing = find_meeting(catalog, meeting_id);
    if (existing != NULL) {
        existing->date = date;
        strncpy(existing->title, title, sizeof(existing->title) - 1);
        existing->title[sizeof(existing->title) - 1] = '\0';
        result->created = 0;
        return;
    }
    if (catalog->count >= MAX_MEETINGS) {
        strcpy(result->err, "CAPACITY");
        return;
    }
    create_meeting(catalog, meeting_id, date, title);
    result->created = 1;
}

void join_meeting(Catalog *catalog, const char *meeting_id, const char *name, const char *role, int weight, MutationResult *result) {
    reset_result(result);
    Meeting *meeting = find_meeting(catalog, meeting_id);
    if (meeting == NULL) {
        strcpy(result->err, "NOT_FOUND");
        return;
    }
    if (meeting->closed) {
        strcpy(result->err, "CLOSED");
        return;
    }
    for (int index = 0; index < meeting->attendee_count; index += 1) {
        if (strcmp(meeting->attendees[index].name, name) == 0) {
            strcpy(result->err, "DUPLICATE");
            return;
        }
    }
    if (meeting->attendee_count >= MAX_ATTENDEES) {
        strcpy(result->err, "CAPACITY");
        return;
    }
    Attendee *attendee = &meeting->attendees[meeting->attendee_count];
    strncpy(attendee->name, name, sizeof(attendee->name) - 1);
    attendee->name[sizeof(attendee->name) - 1] = '\0';
    strncpy(attendee->role, role, sizeof(attendee->role) - 1);
    attendee->role[sizeof(attendee->role) - 1] = '\0';
    attendee->weight = weight;
    meeting->attendee_count += 1;
    result->count = meeting->attendee_count;
}

void add_note(Catalog *catalog, const char *meeting_id, const char *topic, int minutes, int duration, MutationResult *result) {
    reset_result(result);
    Meeting *meeting = find_meeting(catalog, meeting_id);
    if (meeting == NULL) {
        strcpy(result->err, "NOT_FOUND");
        return;
    }
    if (meeting->closed) {
        strcpy(result->err, "CLOSED");
        return;
    }
    for (int index = 0; index < meeting->note_count; index += 1) {
        if (strcmp(meeting->notes[index].topic, topic) == 0) {
            strcpy(result->err, "DUPLICATE");
            return;
        }
    }
    if (meeting->note_count >= MAX_NOTES) {
        strcpy(result->err, "CAPACITY");
        return;
    }
    Note *note = &meeting->notes[meeting->note_count];
    strncpy(note->topic, topic, sizeof(note->topic) - 1);
    note->topic[sizeof(note->topic) - 1] = '\0';
    note->minutes = minutes;
    note->duration = duration;
    meeting->note_count += 1;
    result->count = meeting->note_count;
}

void close_meeting(Catalog *catalog, const char *meeting_id, MutationResult *result) {
    reset_result(result);
    Meeting *meeting = find_meeting(catalog, meeting_id);
    if (meeting == NULL) {
        strcpy(result->err, "NOT_FOUND");
        return;
    }
    if (meeting->closed) {
        strcpy(result->err, "CLOSED");
        return;
    }
    meeting->closed = 1;
    result->score = meeting_score(meeting);
}
