#include "app.hpp"
#include <algorithm>

namespace {

bool parseChordList(const std::vector<std::string> &args, std::size_t start, std::size_t end, std::vector<Chord> &out) {
    std::vector<Chord> chords;
    for (std::size_t i = start; i < end; i += 1) {
        Chord chord;
        if (!parseChord(args[i], chord)) {
            return false;
        }
        chords.push_back(chord);
    }
    out = chords;
    return true;
}

}

std::vector<std::string> executeLoad(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() < 5) {
        return {"ERR ARG"};
    }
    const std::string &tid = args[0];
    if (!validId(tid)) {
        return {"ERR ID"};
    }
    int keyRoot = parseNote(args[1]);
    if (keyRoot < 0) {
        return {"ERR KEY"};
    }
    std::string mode = args[2];
    if (mode != "maj" && mode != "min") {
        return {"ERR KEY"};
    }
    long long tempo = 0;
    if (!parseIntStrict(args[3], tempo)) {
        return {"ERR ARG"};
    }
    if (tempo < 40 || tempo > 240) {
        return {"ERR TEMPO"};
    }
    std::vector<Chord> chords;
    if (!parseChordList(args, 4, args.size(), chords)) {
        return {"ERR CHORD"};
    }
    if (static_cast<int>(chords.size()) > MAX_CHORDS) {
        return {"ERR CAPACITY"};
    }
    Track *existing = store.get(tid);
    if (existing == nullptr && store.count() >= MAX_TRACKS) {
        return {"ERR CAPACITY"};
    }
    Track snapshot;
    if (existing != nullptr) {
        snapshot = existing->clone();
    }
    hist.record(tid, existing == nullptr ? nullptr : &snapshot);
    Track track;
    track.tid = tid;
    track.root = keyRoot;
    track.mode = mode;
    track.tempo = static_cast<int>(tempo);
    track.chords = chords;
    store.put(track);
    return {"OK LOAD " + tid + " " + std::to_string(track.length())};
}

std::vector<std::string> executeAppend(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() < 2) {
        return {"ERR ARG"};
    }
    const std::string &tid = args[0];
    if (!validId(tid)) {
        return {"ERR ID"};
    }
    Track *track = store.get(tid);
    if (track == nullptr) {
        return {"ERR ID"};
    }
    std::vector<Chord> chords;
    if (!parseChordList(args, 1, args.size(), chords)) {
        return {"ERR CHORD"};
    }
    if (track->length() + static_cast<int>(chords.size()) > MAX_CHORDS) {
        return {"ERR CAPACITY"};
    }
    Track snapshot = track->clone();
    hist.record(tid, &snapshot);
    for (std::size_t i = 0; i < chords.size(); i += 1) {
        track->chords.push_back(chords[i]);
    }
    return {"OK APPEND " + tid + " " + std::to_string(track->length())};
}

std::vector<std::string> executeSet(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() < 3) {
        return {"ERR ARG"};
    }
    const std::string &tid = args[0];
    if (!validId(tid)) {
        return {"ERR ID"};
    }
    long long index = 0;
    if (!parseIntStrict(args[1], index)) {
        return {"ERR ARG"};
    }
    Track *track = store.get(tid);
    if (track == nullptr) {
        return {"ERR ID"};
    }
    if (index < 0 || index >= track->length()) {
        return {"ERR RANGE"};
    }
    Chord chord;
    if (!parseChord(args[2], chord)) {
        return {"ERR CHORD"};
    }
    Track snapshot = track->clone();
    hist.record(tid, &snapshot);
    track->chords[static_cast<std::size_t>(index)] = chord;
    return {"OK SET " + tid + " " + std::to_string(index) + " " + canonicalChord(chord)};
}

std::vector<std::string> executeDel(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() < 3) {
        return {"ERR ARG"};
    }
    const std::string &tid = args[0];
    if (!validId(tid)) {
        return {"ERR ID"};
    }
    long long lo = 0;
    long long hi = 0;
    if (!parseIntStrict(args[1], lo) || !parseIntStrict(args[2], hi)) {
        return {"ERR ARG"};
    }
    Track *track = store.get(tid);
    if (track == nullptr) {
        return {"ERR ID"};
    }
    if (lo < 0 || lo > hi || hi >= track->length()) {
        return {"ERR RANGE"};
    }
    long long remaining = track->length() - (hi - lo + 1);
    if (remaining < 1) {
        return {"ERR EMPTY"};
    }
    Track snapshot = track->clone();
    hist.record(tid, &snapshot);
    track->chords.erase(track->chords.begin() + lo, track->chords.begin() + hi + 1);
    return {"OK DEL " + tid + " " + std::to_string(hi - lo + 1) + " " + std::to_string(track->length())};
}
