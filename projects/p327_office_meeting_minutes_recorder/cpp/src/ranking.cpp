#include "app.hpp"

#include <algorithm>

using namespace std;

long long meeting_score(const Meeting &meeting) {
    long long weight_sum = attendee_total(meeting);
    long long minutes = 0;
    long long duration = 0;
    note_totals(meeting, minutes, duration);
    return weight_sum * 100 + minutes * 10 + duration;
}

vector<RankRow> rank_rows(const Catalog &catalog) {
    vector<RankRow> rows;
    for (size_t index = 0; index < catalog.meetings.size(); index += 1) {
        const Meeting &meeting = catalog.meetings[index];
        RankRow row;
        row.id = meeting.id;
        row.date = meeting.date;
        row.score = meeting_score(meeting);
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.date != right.date) {
            return left.date < right.date;
        }
        return left.id < right.id;
    });
    return rows;
}

vector<RankRow> top_meetings(const Catalog &catalog, int limit) {
    vector<RankRow> rows = rank_rows(catalog);
    if (limit <= 0 || static_cast<size_t>(limit) >= rows.size()) {
        return rows;
    }
    rows.resize(static_cast<size_t>(limit));
    return rows;
}
