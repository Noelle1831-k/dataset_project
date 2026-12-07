#include "app.hpp"

string cue_line(const Cue &cue) {
    return to_string(cue.index) + " " + to_string(cue.start) + " " + to_string(cue.end) + " " + cue.status + " " + cue.current_text();
}

bool intersects(const Cue &cue, int low, int high) {
    if (cue.start > high) {
        return false;
    }
    if (cue.end < low) {
        return false;
    }
    return true;
}

vector<string> run_query(AppState &state, const vector<string> &args) {
    if (args.size() != 3) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(args[1], low) || !parse_int(args[2], high)) {
        return err_line("NUM");
    }
    if (low < 0 || high < 0 || low > high) {
        return err_line("RANGE");
    }
    vector<Cue *> hits;
    vector<Cue *> rows = video->sorted_cues();
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (intersects(*rows[i], (int)low, (int)high)) {
            hits.push_back(rows[i]);
        }
    }
    vector<string> lines;
    lines.push_back("QUERY " + video->vid + " " + to_string((int)hits.size()));
    for (size_t i = 0; i < hits.size(); i += 1) {
        lines.push_back(cue_line(*hits[i]));
    }
    return lines;
}
