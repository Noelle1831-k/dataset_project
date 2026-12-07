#include "app.hpp"

Cue::Cue(int idx, int s, int e, const string &txt, const string &tr, const string &st)
    : index(idx), start(s), end(e), text(txt), trans(tr), status(st) {
}

string Cue::current_text() const {
    if (status == "raw") {
        return text;
    }
    return trans;
}

int Cue::duration() const {
    return end - start;
}

Video::Video(const string &id, const string &s, const string &d, int length)
    : vid(id), src(s), dst(d), dur(length) {
}

Cue *Video::find(int index) {
    for (size_t i = 0; i < cues.size(); i += 1) {
        if (cues[i].index == index) {
            return &cues[i];
        }
    }
    return NULL;
}

int Video::count() const {
    return (int)cues.size();
}

bool cue_less(const Cue &a, const Cue &b) {
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return a.index < b.index;
}

vector<Cue *> Video::sorted_cues() {
    vector<Cue *> rows;
    for (size_t i = 0; i < cues.size(); i += 1) {
        rows.push_back(&cues[i]);
    }
    sort(rows.begin(), rows.end(), [](Cue *a, Cue *b) {
        return cue_less(*a, *b);
    });
    return rows;
}

int Video::span_start() {
    vector<Cue *> rows = sorted_cues();
    if (rows.empty()) {
        return 0;
    }
    return rows[0]->start;
}

int Video::span_end() {
    vector<Cue *> rows = sorted_cues();
    if (rows.empty()) {
        return 0;
    }
    return rows[rows.size() - 1]->end;
}

Video *lookup(AppState &state, const string &vid) {
    for (size_t i = 0; i < state.videos.size(); i += 1) {
        if (state.videos[i].vid == vid) {
            return &state.videos[i];
        }
    }
    return NULL;
}

Video *create_video(AppState &state, const string &vid, const string &src, const string &dst, int dur) {
    if (lookup(state, vid) != NULL || state.videos.size() >= 32) {
        return NULL;
    }
    state.videos.push_back(Video(vid, src, dst, dur));
    return &state.videos[state.videos.size() - 1];
}

bool insert_cue(Video &video, const Cue &cue) {
    if (video.find(cue.index) != NULL) {
        return false;
    }
    if (video.count() >= 256) {
        return false;
    }
    video.cues.push_back(cue);
    return true;
}

bool remove_cue(Video &video, int index) {
    for (size_t i = 0; i < video.cues.size(); i += 1) {
        if (video.cues[i].index == index) {
            video.cues.erase(video.cues.begin() + (long)i);
            return true;
        }
    }
    return false;
}

Snap snapshot(const Cue &cue) {
    Snap snap;
    snap.index = cue.index;
    snap.start = cue.start;
    snap.end = cue.end;
    snap.text = cue.text;
    snap.trans = cue.trans;
    snap.status = cue.status;
    return snap;
}

void restore(Video &video, const Snap &snap) {
    Cue cue(snap.index, snap.start, snap.end, snap.text, snap.trans, snap.status);
    Cue *existing = video.find(snap.index);
    if (existing != NULL) {
        *existing = cue;
    } else {
        video.cues.push_back(cue);
    }
}
