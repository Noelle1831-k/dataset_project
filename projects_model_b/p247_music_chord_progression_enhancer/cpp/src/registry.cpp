#include "common.hpp"

using namespace std;
using namespace engine;

int Registry::count() const {
    return static_cast<int>(order.size());
}

bool Registry::has(const string &cid) const {
    return items.find(cid) != items.end();
}

const Chord *Registry::find(const string &cid) const {
    auto found = items.find(cid);
    return found == items.end() ? nullptr : &found->second;
}

string Registry::previous_root(const string &cid) const {
    auto position = std::find(order.begin(), order.end(), cid);
    if (position == order.end() || position == order.begin()) {
        return "";
    }
    return items.at(*(position - 1)).root;
}

Status Registry::add(const string &cid, const string &root, const string &quality, int beats, Chord &out) {
    if (has(cid)) {
        return Status::BadArg;
    }
    Chord chord = dom_make_chord(cid, root, quality, beats, count());
    items.emplace(cid, chord);
    order.push_back(cid);
    out = chord;
    return Status::Ok;
}

Status Registry::update(const string &cid, const string &field, const string &root,
                        const string &quality, int beats, Chord &out) {
    auto found = items.find(cid);
    if (found == items.end()) {
        return Status::NotFound;
    }
    string nextRoot = field == "root" ? root : found->second.root;
    string nextQuality = field == "quality" ? quality : found->second.quality;
    int nextBeats = field == "beats" ? beats : found->second.beats;
    Chord chord = dom_make_chord(cid, nextRoot, nextQuality, nextBeats, found->second.seq);
    found->second = chord;
    out = chord;
    return Status::Ok;
}

Status Registry::remove(const string &cid) {
    auto found = items.find(cid);
    if (found == items.end()) {
        return Status::NotFound;
    }
    items.erase(found);
    order.erase(std::find(order.begin(), order.end(), cid));
    reindex();
    return Status::Ok;
}

vector<Chord> Registry::snapshot() const {
    vector<Chord> state;
    state.reserve(order.size());
    for (const string &cid : order) {
        state.push_back(items.at(cid));
    }
    return state;
}

void Registry::restore(const vector<Chord> &state) {
    items.clear();
    order.clear();
    for (const Chord &saved : state) {
        Chord chord = dom_make_chord(saved.cid, saved.root, saved.quality, saved.beats, saved.seq);
        items.emplace(chord.cid, chord);
        order.push_back(chord.cid);
    }
}

void Registry::reindex() {
    for (int position = 0; position < count(); ++position) {
        items.at(order[static_cast<size_t>(position)]).seq = position;
    }
}
