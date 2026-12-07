#include "app.hpp"

using namespace std;

static Outcome failure(const string &code) {
    Outcome out;
    out.ok = false;
    out.code = code;
    out.inverse.op = "";
    out.inverse.id = "";
    out.inverse.ms = 0;
    out.inverse.bpm = 0;
    return out;
}

static Outcome success(const string &text, const string &op, const string &id,
                       long long ms, long long bpm) {
    Outcome out;
    out.ok = true;
    out.code = "";
    out.text = text;
    out.inverse.op = op;
    out.inverse.id = id;
    out.inverse.ms = ms;
    out.inverse.bpm = bpm;
    return out;
}

Outcome do_load(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return failure("E_ARG");
    }
    const string &tid = args[0];
    if (!valid_track_id(tid)) {
        return failure("E_ARG");
    }
    int base = 0;
    if (!parse_bpm(args[1], 40, 240, base)) {
        return failure("E_ARG");
    }
    if (store_exists(store, tid)) {
        return failure("E_EXISTS");
    }
    store_create(store, tid, base);
    return success("OK LOAD " + tid + " " + to_string(base), "DROP", tid, 0, 0);
}

Outcome do_sample(Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        return failure("E_ARG");
    }
    const string &tid = args[0];
    Track *track = store_get(store, tid);
    if (track == NULL) {
        return failure("E_NOENT");
    }
    long long ms = 0;
    int bpm = 0;
    if (!parse_ms(args[1], ms) || !parse_bpm(args[2], 20, 300, bpm)) {
        return failure("E_ARG");
    }
    if (ms <= last_ms(*track)) {
        return failure("E_ORDER");
    }
    add_sample(*track, ms, bpm);
    return success("OK SAMPLE " + tid + " " + to_string(ms) + " " + to_string(bpm),
                   "REMSAMPLE", tid, ms, 0);
}

Outcome do_set(Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        return failure("E_ARG");
    }
    const string &tid = args[0];
    Track *track = store_get(store, tid);
    if (track == NULL) {
        return failure("E_NOENT");
    }
    long long ms = 0;
    int bpm = 0;
    if (!parse_ms(args[1], ms) || !parse_bpm(args[2], 20, 300, bpm)) {
        return failure("E_ARG");
    }
    int pos = index_of(*track, ms);
    if (pos < 0) {
        return failure("E_MISS");
    }
    int old = track->samples[pos].bpm;
    set_sample(*track, ms, bpm);
    return success("OK SET " + tid + " " + to_string(ms) + " " + to_string(bpm),
                   "SET", tid, ms, old);
}

Outcome do_del(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return failure("E_ARG");
    }
    const string &tid = args[0];
    Track *track = store_get(store, tid);
    if (track == NULL) {
        return failure("E_NOENT");
    }
    long long ms = 0;
    if (!parse_ms(args[1], ms)) {
        return failure("E_ARG");
    }
    int pos = index_of(*track, ms);
    if (pos < 0) {
        return failure("E_MISS");
    }
    int old = track->samples[pos].bpm;
    del_sample(*track, ms);
    return success("OK DEL " + tid + " " + to_string(ms), "ADD", tid, ms, old);
}
