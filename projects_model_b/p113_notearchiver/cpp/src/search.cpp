#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::matches(const Note &note, const Query &query) {
    if (query.book.has_value() && note.book != query.book.value()) {
        return false;
    }
    if (query.status.has_value() && note.status != query.status.value()) {
        return false;
    }
    if (note.words < query.min_words || note.words > query.max_words) {
        return false;
    }
    for (size_t i = 0; i < query.tags.size(); ++i) {
        if (find(note.tags.begin(), note.tags.end(), query.tags[i]) == note.tags.end()) {
            return false;
        }
    }
    return true;
}

vector<Note> engine::scan(const vector<Note> &notes, const Query &query) {
    vector<Note> matched;
    for (size_t i = 0; i < notes.size(); ++i) {
        if (matches(notes[i], query)) {
            matched.push_back(notes[i]);
        }
    }
    return matched;
}

void engine::order_notes(vector<Note> &notes, const string &sort_key, bool descending) {
    stable_sort(notes.begin(), notes.end(),
                [](const Note &a, const Note &b) { return a.nid < b.nid; });
    if (sort_key == "id") {
        stable_sort(notes.begin(), notes.end(),
                    [descending](const Note &a, const Note &b) {
                        return descending ? a.nid > b.nid : a.nid < b.nid;
                    });
        return;
    }
    if (sort_key == "words") {
        stable_sort(notes.begin(), notes.end(),
                    [descending](const Note &a, const Note &b) {
                        return descending ? a.words > b.words : a.words < b.words;
                    });
        return;
    }
    const bool by_title = sort_key == "title";
    stable_sort(notes.begin(), notes.end(),
                [descending, by_title](const Note &a, const Note &b) {
                    if (by_title) {
                        return descending ? a.title > b.title : a.title < b.title;
                    }
                    return descending ? a.rev > b.rev : a.rev < b.rev;
                });
}

vector<Note> engine::rank_notes(const vector<Note> &notes, int count) {
    vector<Note> ordered = notes;
    stable_sort(ordered.begin(), ordered.end(),
                [](const Note &a, const Note &b) { return a.nid < b.nid; });
    stable_sort(ordered.begin(), ordered.end(),
                [](const Note &a, const Note &b) { return a.words > b.words; });
    const size_t take = min(ordered.size(), static_cast<size_t>(count));
    vector<Note> picks(ordered.begin(), ordered.begin() + static_cast<long>(take));
    return picks;
}
