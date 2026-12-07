"use strict";

function statsValues(store) {
    const values = store.liveDurations();
    const count = values.length;
    if (count === 0) {
        return { count: 0, total: 0, mean: 0, median: 0, min: 0, max: 0 };
    }
    let total = 0;
    for (const value of values) {
        total += value;
    }
    const ordered = values.slice();
    ordered.sort((left, right) => left - right);
    const smallest = ordered[0];
    const largest = ordered[count - 1];
    const mean = Math.floor(total / count);
    const middle = Math.floor(count / 2);
    let median = 0;
    if (count % 2 === 1) {
        median = ordered[middle];
    } else {
        median = Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
    }
    return {
        count: count, total: total, mean: mean,
        median: median, min: smallest, max: largest,
    };
}

function statsLine(store) {
    const stats = statsValues(store);
    return "STATS count=" + String(stats.count) +
        " total=" + String(stats.total) +
        " mean=" + String(stats.mean) +
        " median=" + String(stats.median) +
        " min=" + String(stats.min) +
        " max=" + String(stats.max);
}

module.exports = { statsValues, statsLine };
