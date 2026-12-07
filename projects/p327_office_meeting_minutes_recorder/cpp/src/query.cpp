#include "app.hpp"

#include <algorithm>

using namespace std;

vector<MeetingRow> list_meetings(const Catalog &catalog, const string &scope) {
    vector<MeetingRow> rows;
    for (size_t index = 0; index < catalog.meetings.size(); index += 1) {
        const Meeting &meeting = catalog.meetings[index];
        string status = status_text(meeting);
        if (scope != "ALL" && scope != status) {
            continue;
        }
        MeetingRow row;
        row.id = meeting.id;
        row.date = meeting.date;
        row.status = status;
        row.attendees = static_cast<int>(meeting.attendees.size());
        row.notes = static_cast<int>(meeting.notes.size());
        long long minutes = 0;
        long long duration = 0;
        note_totals(meeting, minutes, duration);
        row.minutes = static_cast<int>(minutes);
        row.duration = static_cast<int>(duration);
        row.score = meeting_score(meeting);
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const MeetingRow &left, const MeetingRow &right) {
        if (left.date != right.date) {
            return left.date > right.date;
        }
        return left.id < right.id;
    });
    return rows;
}

vector<const Meeting *> filter_dates(const Catalog &catalog, int date_from, int date_to) {
    vector<const Meeting *> selected;
    for (size_t index = 0; index < catalog.meetings.size(); index += 1) {
        const Meeting &meeting = catalog.meetings[index];
        if (meeting.date >= date_from && meeting.date <= date_to) {
            selected.push_back(&meeting);
        }
    }
    return selected;
}
