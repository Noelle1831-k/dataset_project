#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
i64 lower_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 nearest_rank_p90(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t rank = static_cast<size_t>((9 * ordered.size() + 9) / 10);
    return ordered[rank - 1];
}
}  // namespace

Summary engine::evaluate_summary(const vector<Note> &notes, i64 deleted) {
    vector<i64> values;
    set<string> owners;
    for (const Note &note : notes) {
        values.push_back(note.words);
        owners.insert(note.owner);
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    Summary summary;
    summary.active = static_cast<i64>(notes.size());
    summary.deleted = deleted;
    summary.owners = static_cast<i64>(owners.size());
    summary.total_words = total;
    summary.mean = values.empty() ? 0 : total / static_cast<i64>(values.size());
    summary.median = lower_median(values);
    summary.p90 = nearest_rank_p90(values);
    return summary;
}

string engine::format_stats(const vector<Note> &notes, i64 deleted) {
    Summary data = evaluate_summary(notes, deleted);
    return "STATS active=" + to_string(data.active) +
        " deleted=" + to_string(data.deleted) +
        " owners=" + to_string(data.owners) +
        " total_words=" + to_string(data.total_words) +
        " mean=" + to_string(data.mean) +
        " median=" + to_string(data.median) +
        " p90=" + to_string(data.p90);
}

string engine::format_note(const Note &note) {
    return "NOTE id=" + note.note_id + " owner=" + note.owner +
        " tag=" + note.tag + " words=" + to_string(note.words) +
        " version=" + to_string(note.version) +
        " collaborators=" + collaborators_text(note) +
        " status=" + note.status;
}

string engine::format_history(const Revision &revision) {
    return "HISTORY version=" + to_string(revision.version) +
        " words=" + to_string(revision.words) + " tag=" + revision.tag +
        " owner=" + revision.owner + " actor=" + revision.actor +
        " action=" + revision.action;
}

string engine::format_filter(size_t count) {
    return "FILTER count=" + to_string(count);
}

vector<string> engine::format_ranks(const vector<OwnerRow> &rows, i64 limit) {
    vector<string> lines;
    for (size_t index = 0; index < rows.size() &&
         static_cast<i64>(index) < limit; ++index) {
        const OwnerRow &row = rows[index];
        lines.push_back("RANK rank=" + to_string(index + 1) + " owner=" +
            row.owner + " notes=" + to_string(row.notes) +
            " words=" + to_string(row.words));
    }
    return lines;
}
