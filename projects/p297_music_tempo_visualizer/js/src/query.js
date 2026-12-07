"use strict";

function scan(track, low, high) {
    const samples = track.samples;
    let pos = 0;
    while (pos < samples.length && samples[pos].ms < low) {
        pos += 1;
    }
    const found = [];
    while (pos < samples.length && samples[pos].ms <= high) {
        found.push(samples[pos]);
        pos += 1;
    }
    return found;
}

function summarize(pairs) {
    const count = pairs.length;
    if (count === 0) {
        return { count: 0, avg: 0, low: 0, high: 0, median: 0, first: -1 };
    }
    const values = pairs.map((pair) => pair.bpm);
    let total = 0;
    let low = values[0];
    let high = values[0];
    for (const value of values) {
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    const ordered = values.slice().sort((a, b) => a - b);
    const median = ordered[Math.floor(count / 2)];
    const avg = Math.floor(total / count);
    return { count, avg, low, high, median, first: pairs[0].ms };
}

function format_range(tid, pairs) {
    const info = summarize(pairs);
    if (info.count === 0) {
        return "RANGE " + tid + " 0 0 0 0 0 -1 -1";
    }
    const last = pairs[pairs.length - 1].ms;
    return "RANGE " + tid + " " + info.count + " " + info.avg + " " +
        info.low + " " + info.high + " " + info.median + " " +
        info.first + " " + last;
}

function total_span(pairs) {
    if (pairs.length === 0) {
        return 0;
    }
    return pairs[pairs.length - 1].ms - pairs[0].ms;
}

function count_above(pairs, threshold) {
    let hits = 0;
    for (const pair of pairs) {
        if (pair.bpm > threshold) {
            hits += 1;
        }
    }
    return hits;
}

module.exports = { scan, summarize, format_range, total_span, count_above };
