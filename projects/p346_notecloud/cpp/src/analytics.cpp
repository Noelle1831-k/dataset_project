#include "app.hpp"
#include <map>

pair<string, int> dominant_tag(const vector<Note *> &notes) {
    map<string, int> counts;
    for (size_t i = 0; i < notes.size(); i++) {
        for (size_t j = 0; j < notes[i]->tags.size(); j++) {
            counts[notes[i]->tags[j]] += 1;
        }
    }
    string best = "-";
    int best_count = 0;
    for (map<string, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > best_count || (it->second == best_count && it->first < best)) {
            best = it->first;
            best_count = it->second;
        }
    }
    return make_pair(best, best_count);
}

int score_median(vector<int> scores) {
    if (scores.empty()) {
        return 0;
    }
    sort(scores.begin(), scores.end());
    int count = (int)scores.size();
    return scores[(count - 1) / 2];
}

vector<string> cmd_stats(Store &state, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    vector<Note *> notes = state.alive_notes();
    int count = (int)notes.size();
    int total_bytes = 0;
    int tag_total = 0;
    vector<int> scores;
    for (size_t i = 0; i < notes.size(); i++) {
        total_bytes += notes[i]->body_len;
        tag_total += (int)notes[i]->tags.size();
        scores.push_back(notes[i]->score);
    }
    int mean = count > 0 ? total_bytes / count : 0;
    int median = score_median(scores);
    pair<string, int> top = dominant_tag(notes);
    string top_text = top.first == "-" ? "-" : tag_text(vector<string>(1, top.first));
    return {"STATS nb=" + to_string((int)state.notebooks.size()) + " notes="
            + to_string(count) + " bytes=" + to_string(total_bytes) + " mean="
            + to_string(mean) + " median=" + to_string(median) + " tags="
            + to_string(tag_total) + " top=" + top_text + " topn="
            + to_string(top.second) + " rev=" + to_string(state.rev)};
}
