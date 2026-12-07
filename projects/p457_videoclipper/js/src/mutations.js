"use strict";

const parser = require("./parser");
const history = require("./history");

function durationOf(clip) {
    return clip.end - clip.start;
}

function addClip(store, clipId, source, startText, endText) {
    if (!parser.validToken(clipId, 32)) {
        return "ERR ARG";
    }
    if (!parser.validToken(source, 64)) {
        return "ERR ARG";
    }
    const start = parser.parseIntStrict(startText);
    const end = parser.parseIntStrict(endText);
    if (start === null || end === null) {
        return "ERR ARG";
    }
    if (!parser.inRange(start, 0, parser.MAX_MS)) {
        return "ERR RANGE";
    }
    if (!parser.inRange(end, 0, parser.MAX_MS)) {
        return "ERR RANGE";
    }
    if (end <= start) {
        return "ERR RANGE";
    }
    if (store.has(clipId)) {
        return "ERR DUP";
    }
    const clip = { id: clipId, source: source, start: start, end: end };
    store.put(clip);
    history.recordAdd(store, clipId);
    return "OK " + clipId + " " + String(durationOf(clip));
}

function trimClip(store, clipId, startText, endText) {
    if (!parser.validToken(clipId, 32)) {
        return "ERR ARG";
    }
    const start = parser.parseIntStrict(startText);
    const end = parser.parseIntStrict(endText);
    if (start === null || end === null) {
        return "ERR ARG";
    }
    if (!parser.inRange(start, 0, parser.MAX_MS)) {
        return "ERR RANGE";
    }
    if (!parser.inRange(end, 0, parser.MAX_MS)) {
        return "ERR RANGE";
    }
    if (end <= start) {
        return "ERR RANGE";
    }
    const old = store.get(clipId);
    if (old === null) {
        return "ERR NOTFOUND";
    }
    if (start < old.start || end > old.end) {
        return "ERR RANGE";
    }
    history.recordChange(store, history.ACT_TRIM, old);
    old.start = start;
    old.end = end;
    return "OK " + clipId + " " + String(durationOf(old));
}

function deleteClip(store, clipId) {
    if (!parser.validToken(clipId, 32)) {
        return "ERR ARG";
    }
    const old = store.get(clipId);
    if (old === null) {
        return "ERR NOTFOUND";
    }
    history.recordChange(store, history.ACT_DELETE, old);
    store.remove(clipId);
    return "OK " + clipId;
}

module.exports = { durationOf, addClip, trimClip, deleteClip };
