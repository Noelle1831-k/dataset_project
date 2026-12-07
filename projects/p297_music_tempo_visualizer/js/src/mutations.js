"use strict";

const parser = require("./parser");

function error(code) {
    return { code, text: null, inverse: null };
}

function success(text, inverse) {
    return { code: null, text, inverse };
}

function do_load(store, args) {
    if (args.length !== 2) {
        return error("E_ARG");
    }
    const tid = args[0];
    if (!parser.valid_track_id(tid)) {
        return error("E_ARG");
    }
    const base = parser.parse_bpm(args[1], 40, 240);
    if (base === null) {
        return error("E_ARG");
    }
    if (store.exists(tid)) {
        return error("E_EXISTS");
    }
    store.create(tid, base);
    return success("OK LOAD " + tid + " " + base, { op: "DROP", id: tid });
}

function do_sample(store, args) {
    if (args.length !== 3) {
        return error("E_ARG");
    }
    const tid = args[0];
    const track = store.get(tid);
    if (track === null) {
        return error("E_NOENT");
    }
    const ms = parser.parse_ms(args[1]);
    const bpm = parser.parse_bpm(args[2], 20, 300);
    if (ms === null || bpm === null) {
        return error("E_ARG");
    }
    if (ms <= track.last_ms()) {
        return error("E_ORDER");
    }
    track.add_sample(ms, bpm);
    return success("OK SAMPLE " + tid + " " + ms + " " + bpm,
        { op: "REMSAMPLE", id: tid, ms });
}

function do_set(store, args) {
    if (args.length !== 3) {
        return error("E_ARG");
    }
    const tid = args[0];
    const track = store.get(tid);
    if (track === null) {
        return error("E_NOENT");
    }
    const ms = parser.parse_ms(args[1]);
    const bpm = parser.parse_bpm(args[2], 20, 300);
    if (ms === null || bpm === null) {
        return error("E_ARG");
    }
    const pos = track.index_of(ms);
    if (pos < 0) {
        return error("E_MISS");
    }
    const old = track.samples[pos].bpm;
    track.set_sample(ms, bpm);
    return success("OK SET " + tid + " " + ms + " " + bpm,
        { op: "SET", id: tid, ms, bpm: old });
}

function do_del(store, args) {
    if (args.length !== 2) {
        return error("E_ARG");
    }
    const tid = args[0];
    const track = store.get(tid);
    if (track === null) {
        return error("E_NOENT");
    }
    const ms = parser.parse_ms(args[1]);
    if (ms === null) {
        return error("E_ARG");
    }
    const pos = track.index_of(ms);
    if (pos < 0) {
        return error("E_MISS");
    }
    const old = track.samples[pos].bpm;
    track.del_sample(ms);
    return success("OK DEL " + tid + " " + ms,
        { op: "ADD", id: tid, ms, bpm: old });
}

module.exports = { do_load, do_sample, do_set, do_del };
