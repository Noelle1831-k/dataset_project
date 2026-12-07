#include "app.hpp"

using namespace std;

void History::push(Store &st) {
    frames.push_back(st.snapshot());
    while (static_cast<int>(frames.size()) > UNDO_CAP) {
        frames.erase(frames.begin());
    }
}

bool History::pop(Store &st) {
    if (frames.empty()) {
        return false;
    }
    Snapshot snap = frames.back();
    frames.pop_back();
    st.restore_snapshot(snap);
    return true;
}

int History::depth() const {
    return static_cast<int>(frames.size());
}

vector<string> cmd_hist(Store &st, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_ident(argv[0], 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    Note *note = find_note(st, argv[0]);
    if (note == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    for (size_t i = 0; i < note->versions.size(); i += 1) {
        out.push_back("VER " + to_string(note->versions[i].seq) + " " + note->versions[i].body);
    }
    out.push_back("HIST " + note->id + " " + to_string(note->versions.size()));
    return out;
}

vector<string> cmd_restore(Store &st, History &hist, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!valid_ident(argv[0], 16)) {
        out.push_back("ERR ARG");
        return out;
    }
    int seq = 0;
    if (!parse_uint(argv[1], 1000000, seq)) {
        out.push_back("ERR ARG");
        return out;
    }
    Note *note = find_note(st, argv[0]);
    if (note == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    string body;
    if (!note->find_version(seq, body)) {
        out.push_back("ERR NOVER");
        return out;
    }
    hist.push(st);
    note->body = body;
    note->record(body);
    note->rev += 1;
    note->mod_seq = st.next_seq();
    st.bump("restore", 1);
    out.push_back("OK RESTORE " + note->id + " " + to_string(note->rev));
    return out;
}

vector<string> cmd_undo(Store &st, History &hist, const vector<string> &argv) {
    vector<string> out;
    if (argv.size() != 0) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!hist.pop(st)) {
        out.push_back("ERR NOUNDO");
        return out;
    }
    out.push_back("OK UNDO " + to_string(st.live_count()));
    return out;
}
