#include "common.hpp"
using namespace std;
using namespace engine;

Summary engine::summarize(const vector<Note> &notes) {
    Summary result;
    if (notes.empty()) return result;
    vector<i64> words;
    i64 total = 0;
    for (const Note &note : notes) {
        words.push_back(static_cast<i64>(note.words));
        total += static_cast<i64>(note.words);
    }
    sort(words.begin(), words.end());
    result.count = static_cast<i64>(notes.size());
    result.average = total / result.count;
    result.median = words[(words.size() - 1) / 2];
    i64 rank = (9 * static_cast<i64>(words.size()) + 9) / 10;
    result.p90 = words[static_cast<size_t>(rank - 1)];
    return result;
}

ScoreInfo engine::score_for(const Registry &registry, const Note &note) {
    pair<int, int> degree = registry.degrees(note.ident);
    ScoreInfo info;
    info.score = score_note(note, degree.first, degree.second);
    info.outgoing = degree.first;
    info.incoming = degree.second;
    return info;
}

string engine::note_row(const Registry &registry, const Note &note) {
    ScoreInfo info = score_for(registry, note);
    return "NOTE id=" + note.ident + " title=" + note.title + " color=" + note.color +
           " priority=" + to_string(note.priority) + " words=" + to_string(note.words) +
           " score=" + to_string(info.score) + " out=" + to_string(info.outgoing) +
           " in=" + to_string(info.incoming);
}

string engine::inspect_note(const Registry &registry, const string &ident) {
    const Note *note = registry.get_active(ident);
    if (note == nullptr) fail(Status::NotFound, "NOT_FOUND");
    vector<Note> active = registry.active_notes();
    stable_sort(active.begin(), active.end(), [&registry](const Note &left, const Note &right) {
        i64 left_score = score_for(registry, left).score;
        i64 right_score = score_for(registry, right).score;
        if (left_score != right_score) return left_score > right_score;
        return left.ident < right.ident;
    });
    int rank = 1;
    for (size_t index = 0; index < active.size(); index += 1) {
        if (active[index].ident == ident) {
            rank = static_cast<int>(index) + 1;
            break;
        }
    }
    int less_or_equal = 0;
    for (const Note &item : active) {
        if (item.words <= note->words) less_or_equal += 1;
    }
    int percent = less_or_equal * 100 / static_cast<int>(active.size());
    ScoreInfo info = score_for(registry, *note);
    return "OK INSPECT id=" + ident + " title=" + note->title + " color=" + note->color +
           " priority=" + to_string(note->priority) + " words=" + to_string(note->words) +
           " score=" + to_string(info.score) + " out=" + to_string(info.outgoing) +
           " in=" + to_string(info.incoming) + " rank=" + to_string(rank) +
           " pct=" + to_string(percent);
}
