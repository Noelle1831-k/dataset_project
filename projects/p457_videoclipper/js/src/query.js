"use strict";

const parser = require("./parser");

function clipLine(clip) {
    const duration = clip.end - clip.start;
    return "CLIP " + clip.id + " " + clip.source + " " + String(clip.start) +
        " " + String(clip.end) + " " + String(duration);
}

function parseBounds(minText, maxText) {
    const low = parser.parseIntStrict(minText);
    const high = parser.parseIntStrict(maxText);
    if (low === null || high === null) {
        return { error: "ERR ARG", low: 0, high: 0 };
    }
    if (!parser.inRange(low, 0, parser.MAX_MS)) {
        return { error: "ERR RANGE", low: 0, high: 0 };
    }
    if (!parser.inRange(high, 0, parser.MAX_MS)) {
        return { error: "ERR RANGE", low: 0, high: 0 };
    }
    if (low > high) {
        return { error: "ERR RANGE", low: 0, high: 0 };
    }
    return { error: null, low: low, high: high };
}

function listClips(store, minText, maxText) {
    const bounds = parseBounds(minText, maxText);
    if (bounds.error !== null) {
        return [bounds.error];
    }
    const result = [];
    for (const clip of store.clipsInIdOrder()) {
        const duration = clip.end - clip.start;
        if (duration < bounds.low) {
            continue;
        }
        if (duration > bounds.high) {
            continue;
        }
        result.push(clipLine(clip));
    }
    if (result.length === 0) {
        return ["NONE"];
    }
    return result;
}

module.exports = { clipLine, parseBounds, listClips };
