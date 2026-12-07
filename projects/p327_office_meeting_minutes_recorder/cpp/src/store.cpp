#include "app.hpp"

using namespace std;

Catalog new_catalog() {
    Catalog catalog;
    return catalog;
}

Catalog clone_catalog(const Catalog &catalog) {
    Catalog copy;
    for (size_t index = 0; index < catalog.meetings.size(); index += 1) {
        copy.meetings.push_back(catalog.meetings[index]);
    }
    return copy;
}

Meeting *find_meeting(Catalog &catalog, const string &meeting_id) {
    for (size_t index = 0; index < catalog.meetings.size(); index += 1) {
        if (catalog.meetings[index].id == meeting_id) {
            return &catalog.meetings[index];
        }
    }
    return nullptr;
}

Meeting *create_meeting(Catalog &catalog, const string &meeting_id, int date, const string &title) {
    Meeting meeting;
    meeting.id = meeting_id;
    meeting.date = date;
    meeting.title = title;
    meeting.closed = false;
    catalog.meetings.push_back(meeting);
    return &catalog.meetings.back();
}

long long attendee_total(const Meeting &meeting) {
    long long total = 0;
    for (size_t index = 0; index < meeting.attendees.size(); index += 1) {
        total += meeting.attendees[index].weight;
    }
    return total;
}

void note_totals(const Meeting &meeting, long long &minutes, long long &duration) {
    minutes = 0;
    duration = 0;
    for (size_t index = 0; index < meeting.notes.size(); index += 1) {
        minutes += meeting.notes[index].minutes;
        duration += meeting.notes[index].duration;
    }
}

string status_text(const Meeting &meeting) {
    return meeting.closed ? "CLOSED" : "OPEN";
}
