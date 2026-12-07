"use strict";

const { countByStatus } = require("./query");

function computeStats(segments) {
    const count = segments.length;
    const scores = segments.map((item) => item.score);
    scores.sort((left, right) => left - right);
    let delays = 0;
    let incidents = 0;
    for (const item of segments) {
        delays += item.delay;
        incidents += item.incidents;
    }
    if (count === 0) {
        return { n: 0, avg: 0, median: 0, max: 0, delay: 0,
            incidents: 0, counts: countByStatus(segments) };
    }
    let total = 0;
    for (const score of scores) {
        total += score;
    }
    const avg = Math.floor(total / count);
    const middle = Math.floor(count / 2);
    let median = scores[middle];
    if (count % 2 === 0) {
        median = Math.floor((scores[middle - 1] + scores[middle]) / 2);
    }
    return { n: count, avg, median, max: scores[scores.length - 1],
        delay: delays, incidents, counts: countByStatus(segments) };
}

function formatStats(stats) {
    const counts = stats.counts;
    return "STATS " + stats.n + " " + stats.avg + " " + stats.median
        + " " + stats.max + " " + stats.delay + " " + stats.incidents
        + " " + counts.FREE + " " + counts.MODERATE + " " + counts.HEAVY
        + " " + counts.SEVERE;
}

module.exports = { computeStats, formatStats };
