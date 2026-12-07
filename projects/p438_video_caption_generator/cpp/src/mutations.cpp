/* Create/update/delete transitions plus the caption generation trigger. */

#include "app.hpp"

static vector<string> error(const string &code) {
    return vector<string>{"ERR " + code};
}

vector<string> handle_add(Store &store, const vector<string> &args) {
    if (args.size() != 4u) {
        return error("SYNTAX");
    }
    const string &vid = args[0];
    const string &lang = args[2];
    if (!valid_id(vid)) {
        return error("ID");
    }
    if (!valid_lang(lang)) {
        return error("LANG");
    }
    long long dur = 0;
    if (!parse_int(args[1], dur)) {
        return error("SYNTAX");
    }
    if (dur < DUR_MIN || dur > DUR_MAX) {
        return error("RANGE");
    }
    long long base = 0;
    if (!parse_int(args[3], base)) {
        return error("SYNTAX");
    }
    if (base < BASE_MIN || base > BASE_MAX) {
        return error("RANGE");
    }
    if (store_has(store, vid)) {
        return error("DUP_ID");
    }
    if (store_at_capacity(store)) {
        return error("CAPACITY");
    }
    Video fresh;
    fresh.vid = vid;
    fresh.dur = dur;
    fresh.lang = lang;
    fresh.base = base;
    fresh.generated = false;
    fresh.score = 0;
    fresh.lines = 0;
    store_put(store, fresh);
    return vector<string>{"OK ADD " + vid};
}

vector<string> handle_seg(Store &store, const vector<string> &args) {
    if (args.size() < 4u) {
        return error("SYNTAX");
    }
    const string &vid = args[0];
    Video *video = store_get(store, vid);
    if (video == nullptr) {
        return error("UNKNOWN_VIDEO");
    }
    if (video->generated) {
        return error("STATE");
    }
    if (static_cast<int>(video->segs.size()) >= MAX_SEGMENTS) {
        return error("CAPACITY");
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(args[1], start) || !parse_int(args[2], end)) {
        return error("SYNTAX");
    }
    if (start < 0 || end > video->dur) {
        return error("RANGE");
    }
    if (end - start < SEG_MIN_MS) {
        return error("RANGE");
    }
    string text;
    if (!parse_words(args, 3, text)) {
        return error("TEXT");
    }
    for (const Segment &seg : video->segs) {
        if (start < seg.end && end > seg.start) {
            return error("OVERLAP");
        }
    }
    Segment fresh;
    fresh.start = start;
    fresh.end = end;
    fresh.text = text;
    video->segs.push_back(fresh);
    video->segs = sorted_segs(*video);
    return vector<string>{"OK SEG " + vid + " " + to_string(seg_count(*video))};
}

vector<string> handle_gen(Store &store, const vector<string> &args) {
    if (args.size() != 1u) {
        return error("SYNTAX");
    }
    Video *video = store_get(store, args[0]);
    if (video == nullptr) {
        return error("UNKNOWN_VIDEO");
    }
    if (video->segs.empty() || video->generated) {
        return error("STATE");
    }
    BuildResult built = build_captions(*video);
    video->cues = built.cues;
    video->score = built.score;
    video->lines = built.lines;
    video->generated = true;
    vector<string> out;
    out.push_back("OK GEN " + video->vid + " " + to_string(seg_count(*video)) +
                  " " + to_string(built.lines) + " " + to_string(built.score));
    for (const Cue &cue : built.cues) {
        out.push_back("CUE " + to_string(cue.seg) + " " + to_string(cue.start) +
                      " " + to_string(cue.end) + " " + to_string(cue.line) +
                      " " + cue.text);
    }
    return out;
}

vector<string> handle_del(Store &store, const vector<string> &args) {
    if (args.size() != 1u) {
        return error("SYNTAX");
    }
    const string &vid = args[0];
    if (!store_has(store, vid)) {
        return error("UNKNOWN_VIDEO");
    }
    store_drop(store, vid);
    return vector<string>{"OK DEL " + vid};
}

vector<string> apply_mutation(Store &store, History &history, const string &cmd,
                              const vector<string> &args) {
    history_push(history, store);
    vector<string> rows;
    if (cmd == "ADD") {
        rows = handle_add(store, args);
    } else if (cmd == "SEG") {
        rows = handle_seg(store, args);
    } else if (cmd == "GEN") {
        rows = handle_gen(store, args);
    } else {
        rows = handle_del(store, args);
    }
    if (!rows.empty() && rows[0].rfind("ERR", 0) == 0) {
        history_discard(history);
    }
    return rows;
}
