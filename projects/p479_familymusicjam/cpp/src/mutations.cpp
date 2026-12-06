#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

string fieldValue(const string &field, const string &tok, int &out) {
    int low = 0;
    int high = 0;
    if (field == "muted") {
        low = 0;
        high = 1;
    } else if (field == "tempo") {
        low = 40;
        high = 240;
    } else if (field == "start") {
        low = 0;
        high = 120000;
    } else if (field == "duration") {
        low = 100;
        high = 30000;
    } else if (field == "volume") {
        low = 0;
        high = 100;
    } else {
        return ERR_ARG;
    }
    long long raw = 0;
    if (!parseInteger(tok, raw)) {
        return ERR_ARG;
    }
    if (raw < (long long)low || raw > (long long)high) {
        return ERR_RANGE;
    }
    out = (int)raw;
    return "";
}

void setFieldInt(Track &track, const string &field, int value) {
    if (field == "tempo") {
        track.tempo = value;
    } else if (field == "start") {
        track.start = value;
    } else if (field == "duration") {
        track.duration = value;
    } else if (field == "volume") {
        track.volume = value;
    } else if (field == "muted") {
        track.muted = value;
    }
}

vector<string> doAdd(Store &store, History &hist, const vector<string> &tokens) {
    if (tokens.size() < 6 || tokens.size() > 8) {
        return {string("ERR ") + ERR_SYNTAX};
    }
    const string &tid = tokens[1];
    if (!validId(tid)) {
        return {string("ERR ") + ERR_ARG};
    }
    if (!isInstrument(tokens[2])) {
        return {string("ERR ") + ERR_ARG};
    }
    int tempo = 0;
    int start = 0;
    int duration = 0;
    bool okTempo = parseBounded(tokens[3], 40, 240, tempo);
    bool okStart = parseBounded(tokens[4], 0, 120000, start);
    bool okDuration = parseBounded(tokens[5], 100, 30000, duration);
    if (!okTempo || !okStart || !okDuration) {
        return {string("ERR ") + ERR_RANGE};
    }
    int volume = DEFAULT_VOLUME;
    int muted = DEFAULT_MUTED;
    if (tokens.size() >= 7) {
        if (!parseBounded(tokens[6], 0, 100, volume)) {
            return {string("ERR ") + ERR_RANGE};
        }
    }
    if (tokens.size() >= 8) {
        if (!parseBounded(tokens[7], 0, 1, muted)) {
            return {string("ERR ") + ERR_RANGE};
        }
    }
    if (store.get(tid) != nullptr) {
        return {string("ERR ") + ERR_DUP};
    }
    Track track = makeTrack(tid, toLower(tokens[2]), tempo, start, duration, volume, muted);
    store.add(track);
    UndoRecord rec;
    rec.op = "ADD";
    rec.id = tid;
    rec.field = "";
    rec.prevText = "";
    rec.prev = 0;
    hist.push(rec);
    return {"OK ADD " + tid};
}

vector<string> doSet(Store &store, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return {string("ERR ") + ERR_SYNTAX};
    }
    const string &tid = tokens[1];
    if (!validId(tid)) {
        return {string("ERR ") + ERR_ARG};
    }
    const string &field = toLower(tokens[2]);
    if (!isField(field)) {
        return {string("ERR ") + ERR_ARG};
    }
    Track *track = store.get(tid);
    if (track == nullptr) {
        return {string("ERR ") + ERR_MISSING};
    }
    UndoRecord rec;
    rec.op = "SET";
    rec.id = tid;
    rec.field = field;
    rec.prev = 0;
    rec.prevText = "";
    if (field == "instrument") {
        if (!isInstrument(tokens[3])) {
            return {string("ERR ") + ERR_ARG};
        }
        rec.prevText = track->instrument;
        track->instrument = toLower(tokens[3]);
    } else {
        int value = 0;
        string err = fieldValue(field, tokens[3], value);
        if (!err.empty()) {
            return {string("ERR ") + err};
        }
        if (field == "tempo") {
            rec.prev = track->tempo;
        } else if (field == "start") {
            rec.prev = track->start;
        } else if (field == "duration") {
            rec.prev = track->duration;
        } else if (field == "volume") {
            rec.prev = track->volume;
        } else {
            rec.prev = track->muted;
        }
        setFieldInt(*track, field, value);
    }
    hist.push(rec);
    return {"OK SET " + tid};
}

vector<string> doDel(Store &store, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {string("ERR ") + ERR_SYNTAX};
    }
    const string &tid = tokens[1];
    if (!validId(tid)) {
        return {string("ERR ") + ERR_ARG};
    }
    Track track;
    if (!store.remove(tid, track)) {
        return {string("ERR ") + ERR_MISSING};
    }
    UndoRecord rec;
    rec.op = "DEL";
    rec.id = tid;
    rec.field = "";
    rec.prevText = "";
    rec.prev = 0;
    rec.track = track;
    hist.push(rec);
    return {"OK DEL " + tid};
}

}  // namespace jam
