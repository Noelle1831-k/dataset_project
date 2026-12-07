#include "app.hpp"

using namespace std;

Note::Note() {
    rev = 1;
    mod_seq = 0;
    vnext = 2;
}

Note::Note(const string &nid, const string &ttl, const string &bdy,
           const string &tg, int stamp) {
    id = nid;
    title = ttl;
    body = bdy;
    tag = tg;
    rev = 1;
    mod_seq = stamp;
    vnext = 2;
    versions.push_back(Version{1, body});
}

void Note::record(const string &fresh) {
    Version entry;
    entry.seq = vnext;
    entry.body = fresh;
    versions.push_back(entry);
    vnext += 1;
    while (static_cast<int>(versions.size()) > VERS_CAP) {
        versions.erase(versions.begin());
    }
}

bool Note::find_version(int seq, string &out) const {
    for (size_t i = 0; i < versions.size(); i += 1) {
        if (versions[i].seq == seq) {
            out = versions[i].body;
            return true;
        }
    }
    return false;
}

Store::Store() {
    seq = 0;
    counters["create"] = 0;
    counters["edit"] = 0;
    counters["tag"] = 0;
    counters["del"] = 0;
    counters["restore"] = 0;
    counters["sync"] = 0;
    counters["synced"] = 0;
}

int Store::next_seq() {
    seq += 1;
    return seq;
}

Note *Store::get(const string &nid) {
    map<string, Note>::iterator it = notes.find(nid);
    if (it == notes.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::put(const Note &note) {
    notes[note.id] = note;
}

bool Store::remove(const string &nid) {
    map<string, Note>::iterator it = notes.find(nid);
    if (it == notes.end()) {
        return false;
    }
    notes.erase(it);
    return true;
}

int Store::live_count() const {
    return static_cast<int>(notes.size());
}

void Store::bump(const string &key, int amount) {
    counters[key] += amount;
}

Snapshot Store::snapshot() const {
    Snapshot snap;
    snap.notes = notes;
    snap.devices = devices;
    snap.seq = seq;
    snap.counters = counters;
    return snap;
}

void Store::restore_snapshot(const Snapshot &snap) {
    notes = snap.notes;
    devices = snap.devices;
    seq = snap.seq;
    counters = snap.counters;
}

Note *find_note(Store &st, const string &nid) {
    if (nid.empty()) {
        return NULL;
    }
    return st.get(nid);
}
