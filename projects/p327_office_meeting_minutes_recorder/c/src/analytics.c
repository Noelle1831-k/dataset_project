#include "app.h"

Stats compute_stats(const Catalog *catalog, int date_from, int date_to) {
    int indices[MAX_MEETINGS];
    int selected = filter_dates(catalog, date_from, date_to, indices, MAX_MEETINGS);
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    long long total_score = 0;
    for (int position = 0; position < selected; position += 1) {
        const Meeting *meeting = &catalog->meetings[indices[position]];
        total_score += meeting_score(meeting);
        if (meeting->closed) {
            stats.closed += 1;
        }
        stats.attendees += meeting->attendee_count;
        stats.notes += meeting->note_count;
        for (int index = 0; index < meeting->note_count; index += 1) {
            stats.minutes += meeting->notes[index].minutes;
        }
    }
    stats.count = selected;
    if (stats.count > 0) {
        stats.mean_score = total_score / stats.count;
    }
    return stats;
}
