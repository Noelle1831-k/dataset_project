#include "app.hpp"

bool compare_notes(const Note *a, const Note *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->title != b->title) {
        return a->title < b->title;
    }
    return a->note_id < b->note_id;
}

void sort_notes(vector<Note *> &notes) {
    sort(notes.begin(), notes.end(), compare_notes);
}

vector<Note *> build_ranking(vector<Note *> notes, int limit) {
    sort_notes(notes);
    while ((int)notes.size() > limit) {
        notes.pop_back();
    }
    return notes;
}

vector<string> cmd_top(Store &state, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int limit = 0;
    if (!parse_int(args[0], 1, 100, limit)) {
        return {"ERR ARG"};
    }
    vector<Note *> ranked = build_ranking(state.alive_notes(), limit);
    vector<string> lines;
    lines.push_back("TOP " + to_string((int)ranked.size()));
    for (size_t i = 0; i < ranked.size(); i++) {
        Note *note = ranked[i];
        lines.push_back(note->note_id + " " + to_string(note->score) + " "
            + note->title + " " + note->nb_id);
    }
    return lines;
}
