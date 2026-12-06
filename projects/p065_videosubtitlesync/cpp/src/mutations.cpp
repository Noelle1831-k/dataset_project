#include "app.hpp"

using namespace std;

static const ll HASH_MAX = 1000000000;
static const ll TIME_MAX = 1000000000;
static const ll OFFSET_LIMIT = 1000000;

string doLoad(Store &store, UndoLog &log, const vector<string> &args) {
    if (!arity(args, 4)) {
        return "ERR ARGS";
    }
    string tid;
    ll videoHash = 0;
    ll fps = 0;
    ll cap = 0;
    if (!parseIdent(args[0], tid)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[1], 1, HASH_MAX, videoHash)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[2], 1, 120, fps)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[3], 0, 2000, cap)) {
        return "ERR ARGS";
    }
    if (store.exists(tid)) {
        return "ERR DUP";
    }
    Track *track = store.acquire(tid, videoHash, (int)fps, (int)cap);
    if (track == NULL) {
        return "ERR CAP";
    }
    log.push("load", tid, 0, 0);
    return "OK " + tid;
}

string doCue(Store &store, UndoLog &log, const vector<string> &args) {
    if (!arity(args, 4)) {
        return "ERR ARGS";
    }
    string tid;
    ll start = 0;
    ll end = 0;
    ll text = 0;
    if (!parseIdent(args[0], tid)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[1], 0, TIME_MAX, start)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[2], 1, TIME_MAX, end)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[3], 1, HASH_MAX, text)) {
        return "ERR ARGS";
    }
    if (start >= end) {
        return "ERR RANGE";
    }
    Track *track = store.find(tid);
    if (track == NULL) {
        return "ERR NOENT";
    }
    if ((int)track->cues.size() >= track->cap) {
        return "ERR CAP";
    }
    Cue cue;
    cue.start = start;
    cue.end = end;
    cue.text = text;
    track->cues.push_back(cue);
    log.push("cue", tid, 0, 0);
    return "OK " + to_string(track->cues.size());
}

string doShift(Store &store, UndoLog &log, const vector<string> &args) {
    if (!arity(args, 2)) {
        return "ERR ARGS";
    }
    string tid;
    ll delta = 0;
    if (!parseIdent(args[0], tid)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[1], -OFFSET_LIMIT, OFFSET_LIMIT, delta)) {
        return "ERR ARGS";
    }
    Track *track = store.find(tid);
    if (track == NULL) {
        return "ERR NOENT";
    }
    ll total = track->offset + delta;
    if (total < -MAX_OFFSET || total > MAX_OFFSET) {
        return "ERR RANGE";
    }
    ll previous = track->offset;
    track->offset = total;
    log.push("shift", tid, previous, track->bp);
    return "OK " + to_string(total);
}

string doDrift(Store &store, UndoLog &log, const vector<string> &args) {
    if (!arity(args, 2)) {
        return "ERR ARGS";
    }
    string tid;
    ll factor = 0;
    if (!parseIdent(args[0], tid)) {
        return "ERR ARGS";
    }
    if (!parseBounded(args[1], MIN_BP, MAX_BP, factor)) {
        return "ERR ARGS";
    }
    Track *track = store.find(tid);
    if (track == NULL) {
        return "ERR NOENT";
    }
    if (track->bp == (int)factor) {
        return "OK " + to_string(factor);
    }
    ll previous = track->bp;
    track->bp = (int)factor;
    log.push("drift", tid, track->offset, previous);
    return "OK " + to_string(factor);
}

string doDrop(Store &store, UndoLog &log, const vector<string> &args) {
    if (!arity(args, 1)) {
        return "ERR ARGS";
    }
    string tid;
    if (!parseIdent(args[0], tid)) {
        return "ERR ARGS";
    }
    Track *track = store.find(tid);
    if (track == NULL) {
        return "ERR NOENT";
    }
    track->state = DROPPED;
    log.push("drop", tid, 0, 0);
    return "OK " + to_string(store.activeCount());
}
