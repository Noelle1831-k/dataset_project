#include "app.hpp"

vector<string> cmd_list(Store &state, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int min_score = 0;
    if (!is_ident(args[0], MAX_ID_LEN) || !parse_int(args[1], 0, 1000, min_score)) {
        return {"ERR ARG"};
    }
    Notebook *notebook = state.get_notebook(args[0]);
    if (notebook == nullptr) {
        return {"ERR NOENT"};
    }
    vector<Note *> matches;
    vector<Note *> live = state.alive_notes();
    for (size_t i = 0; i < live.size(); i++) {
        if (live[i]->nb_id == args[0] && live[i]->score >= min_score) {
            matches.push_back(live[i]);
        }
    }
    sort_notes(matches);
    vector<string> lines;
    lines.push_back("LIST " + to_string((int)matches.size()));
    for (size_t i = 0; i < matches.size(); i++) {
        Note *note = matches[i];
        lines.push_back(note->note_id + " " + to_string(note->score) + " "
            + to_string(note->body_len) + " " + note->title + " "
            + to_string((int)note->tags.size()));
    }
    return lines;
}
