#include "app.hpp"

using namespace std;

Stats compute_stats(const Catalog &catalog, int date_from, int date_to) {
    vector<const Meeting *> selected = filter_dates(catalog, date_from, date_to);
    Stats stats;
    long long total_score = 0;
    for (size_t index = 0; index < selected.size(); index += 1) {
        const Meeting *meeting = selected[index];
        total_score += meeting_score(*meeting);
        if (meeting->closed) {
            stats.closed += 1;
        }
        stats.attendees += static_cast<int>(meeting->attendees.size());
        stats.notes += static_cast<int>(meeting->notes.size());
        for (size_t note_index = 0; note_index < meeting->notes.size(); note_index += 1) {
            stats.minutes += meeting->notes[note_index].minutes;
        }
    }
    stats.count = static_cast<int>(selected.size());
    if (stats.count > 0) {
        stats.mean_score = total_score / stats.count;
    }
    return stats;
}
