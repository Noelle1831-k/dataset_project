#include "app.hpp"

int cue_chars(const Cue &cue) {
    return (int)cue.current_text().size();
}

int cue_risk(const Cue &cue) {
    int chars = cue_chars(cue);
    int budget = (cue.duration() * 20) / 1000;
    int over = chars - budget;
    int risk = over > 0 ? over : 0;
    if (cue.status == "raw") {
        risk += 5;
    }
    return risk;
}

vector<string> run_rank(AppState &state, const vector<string> &args) {
    if (args.size() != 2) {
        return err_line("ARGC");
    }
    if (!valid_id(args[0])) {
        return err_line("BAD_ID");
    }
    Video *video = lookup(state, args[0]);
    if (video == NULL) {
        return err_line("NO_VIDEO");
    }
    long long k = 0;
    if (!parse_int(args[1], k)) {
        return err_line("NUM");
    }
    if (k <= 0 || k > 256) {
        return err_line("RANGE");
    }
    vector<Cue *> rows = video->sorted_cues();
    vector<int> risks;
    for (size_t i = 0; i < rows.size(); i += 1) {
        risks.push_back(cue_risk(*rows[i]));
    }
    vector<size_t> order;
    for (size_t i = 0; i < rows.size(); i += 1) {
        order.push_back(i);
    }
    sort(order.begin(), order.end(), [&rows, &risks](size_t a, size_t b) {
        if (risks[a] != risks[b]) {
            return risks[a] > risks[b];
        }
        if (rows[a]->start != rows[b]->start) {
            return rows[a]->start < rows[b]->start;
        }
        return rows[a]->index < rows[b]->index;
    });
    int keep = (int)k;
    if (keep > (int)rows.size()) {
        keep = (int)rows.size();
    }
    vector<string> lines;
    lines.push_back("RANK " + video->vid + " " + to_string(keep));
    for (int pos = 0; pos < keep; pos += 1) {
        size_t idx = order[pos];
        Cue *cue = rows[idx];
        lines.push_back(to_string(pos + 1) + " " + to_string(cue->index) + " " + to_string(risks[idx]) + " " +
                        to_string(cue_chars(*cue)) + " " + to_string(cue->start) + " " + to_string(cue->end));
    }
    return lines;
}
