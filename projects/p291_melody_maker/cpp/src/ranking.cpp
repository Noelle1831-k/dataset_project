#include "app.hpp"

bool in_scale(const Store &st, int pitch)
{
    if (pitch < 0) {
        return false;
    }
    unsigned bit = 1u << (pitch % 12);
    return (style_mask(st) & bit) != 0;
}

long long note_score(const Store &st, const Note &note)
{
    long long base = static_cast<long long>(note.dur) * static_cast<long long>(note.vel) +
                     static_cast<long long>(note.pitch) * 7;
    if (in_scale(st, note.pitch)) {
        return base + SCALE_BONUS;
    }
    return base;
}

static bool row_less(const RankRow &left, const RankRow &right)
{
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

std::vector<RankRow> rank_notes(const Store &st, int k)
{
    std::vector<RankRow> rows;
    for (size_t i = 0; i < st.events.size(); ++i) {
        RankRow row;
        row.id = st.events[i].id;
        row.score = note_score(st, st.events[i]);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), row_less);
    int limit = k;
    if (limit > static_cast<int>(rows.size())) {
        limit = static_cast<int>(rows.size());
    }
    std::vector<RankRow> ranked;
    for (int i = 0; i < limit; ++i) {
        ranked.push_back(rows[static_cast<size_t>(i)]);
    }
    return ranked;
}
