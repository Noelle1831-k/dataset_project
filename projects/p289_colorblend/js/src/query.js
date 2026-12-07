"use strict";

function divTrunc(numerator, denominator) {
    if (numerator >= 0) {
        return Math.floor(numerator / denominator);
    }
    return -Math.floor(-numerator / denominator);
}

function mixChannel(low, high, rise, run) {
    const value = low + divTrunc((high - low) * rise, run);
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

function channels(stop) {
    return [stop.r, stop.g, stop.b, stop.a];
}

function blendColor(store, pos) {
    const ordered = store.ordered();
    if (ordered.length === 0) {
        return null;
    }
    const first = ordered[0];
    if (pos <= first.pos) {
        return channels(first);
    }
    const highestPos = ordered[ordered.length - 1].pos;
    let highest = ordered[0];
    for (const item of ordered) {
        if (item.pos === highestPos) {
            highest = item;
            break;
        }
    }
    if (pos >= highestPos) {
        return channels(highest);
    }
    let lower = null;
    let upper = null;
    for (const item of ordered) {
        if (item.pos === pos) {
            return channels(item);
        }
        if (item.pos < pos) {
            if (lower === null || item.pos > lower.pos) {
                lower = item;
            }
        } else if (upper === null) {
            upper = item;
        }
    }
    const run = upper.pos - lower.pos;
    const rise = pos - lower.pos;
    const red = mixChannel(lower.r, upper.r, rise, run);
    const green = mixChannel(lower.g, upper.g, rise, run);
    const blue = mixChannel(lower.b, upper.b, rise, run);
    const alpha = mixChannel(lower.a, upper.a, rise, run);
    return [red, green, blue, alpha];
}

function formatListing(store) {
    const ordered = store.ordered();
    const lines = ["OK LIST " + ordered.length];
    for (const item of ordered) {
        lines.push("ITEM " + item.sid + " " + item.pos + " " + item.r + " " +
            item.g + " " + item.b + " " + item.a);
    }
    return lines;
}

module.exports = { divTrunc, mixChannel, blendColor, formatListing };
