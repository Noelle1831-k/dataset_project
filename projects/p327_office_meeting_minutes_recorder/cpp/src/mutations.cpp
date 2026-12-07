#include "app.hpp"

using namespace std;

const size_t MAX_ATTENDEES = 16;
const size_t MAX_NOTES = 24;

MutationResult set_meeting(Catalog &catalog, const string &meeting_id, int date, const string &title) {
    MutationResult result;
    Meeting *existing = find_meeting(catalog, meeting_id);
    if (existing != nullptr) {
        existing->date = date;
        existing->title = title;
        result.created = false;
        return result;
    }
    if (catalog.meetings.size() >= 64) {
        result.err = "CAPACITY";
        return result;
    }
    create_meeting(catalog, meeting_id, date, title);
    result.created = true;
    return result;
}

MutationResult join_meeting(Catalog &catalog, const string &meeting_id, const string &name, const string &role, int weight) {
    MutationResult result;
    Meeting *meeting = find_meeting(catalog, meeting_id);
    if (meeting == nullptr) {
        result.err = "NOT_FOUND";
        return result;
    }
    if (meeting->closed) {
        result.err = "CLOSED";
        return result;
    }
    for (size_t index = 0; index < meeting->attendees.size(); index += 1) {
        if (meeting->attendees[index].name == name) {
            result.err = "DUPLICATE";
            return result;
        }
    }
    if (meeting->attendees.size() >= MAX_ATTENDEES) {
        result.err = "CAPACITY";
        return result;
    }
    Attendee attendee;
    attendee.name = name;
    attendee.role = role;
    attendee.weight = weight;
    meeting->attendees.push_back(attendee);
    result.count = static_cast<int>(meeting->attendees.size());
    return result;
}

MutationResult add_note(Catalog &catalog, const string &meeting_id, const string &topic, int minutes, int duration) {
    MutationResult result;
    Meeting *meeting = find_meeting(catalog, meeting_id);
    if (meeting == nullptr) {
        result.err = "NOT_FOUND";
        return result;
    }
    if (meeting->closed) {
        result.err = "CLOSED";
        return result;
    }
    for (size_t index = 0; index < meeting->notes.size(); index += 1) {
        if (meeting->notes[index].topic == topic) {
            result.err = "DUPLICATE";
            return result;
        }
    }
    if (meeting->notes.size() >= MAX_NOTES) {
        result.err = "CAPACITY";
        return result;
    }
    Note note;
    note.topic = topic;
    note.minutes = minutes;
    note.duration = duration;
    meeting->notes.push_back(note);
    result.count = static_cast<int>(meeting->notes.size());
    return result;
}

MutationResult close_meeting(Catalog &catalog, const string &meeting_id) {
    MutationResult result;
    Meeting *meeting = find_meeting(catalog, meeting_id);
    if (meeting == nullptr) {
        result.err = "NOT_FOUND";
        return result;
    }
    if (meeting->closed) {
        result.err = "CLOSED";
        return result;
    }
    meeting->closed = true;
    result.score = meeting_score(*meeting);
    return result;
}
