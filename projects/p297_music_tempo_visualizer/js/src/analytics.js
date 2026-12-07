"use strict";

function delta_total(values) {
    let total = 0;
    for (let i = 1; i < values.length; i += 1) {
        let diff = values[i] - values[i - 1];
        if (diff < 0) {
            diff = -diff;
        }
        total += diff;
    }
    return total;
}

function deviation_total(values, base) {
    let total = 0;
    for (const value of values) {
        let diff = value - base;
        if (diff < 0) {
            diff = -diff;
        }
        total += diff;
    }
    return total;
}

function peak_sample(samples) {
    if (samples.length === 0) {
        return -1;
    }
    let best_ms = samples[0].ms;
    let best_bpm = samples[0].bpm;
    for (let i = 1; i < samples.length; i += 1) {
        if (samples[i].bpm > best_bpm) {
            best_bpm = samples[i].bpm;
            best_ms = samples[i].ms;
        }
    }
    return best_ms;
}

function compute(track) {
    const values = track.bpm_values();
    const count = values.length;
    const base = track.base;
    if (count === 0) {
        return { n: 0, base, min: 0, max: 0, avg: 0, median: 0,
            spread: 0, delta: 0, dev: 0, peak_ms: -1 };
    }
    const ordered = values.slice().sort((a, b) => a - b);
    const low = ordered[0];
    const high = ordered[ordered.length - 1];
    let total = 0;
    for (const value of values) {
        total += value;
    }
    const avg = Math.floor(total / count);
    const median = ordered[Math.floor(count / 2)];
    return { n: count, base, min: low, max: high, avg, median,
        spread: high - low, delta: delta_total(values),
        dev: deviation_total(values, base), peak_ms: peak_sample(track.samples) };
}

function format_stats(track) {
    const stats = compute(track);
    return "STATS " + track.tid + " " + stats.n + " " + stats.base + " " +
        stats.min + " " + stats.max + " " + stats.avg + " " + stats.median +
        " " + stats.spread + " " + stats.delta + " " + stats.dev + " " +
        stats.peak_ms;
}

module.exports = { delta_total, deviation_total, peak_sample, compute, format_stats };
