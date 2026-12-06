"use strict";

const ranking = require("./ranking");

function averageProgress(total, count) {
    if (count <= 0) {
        return 0;
    }
    return Math.floor(total / count);
}

function totals(state) {
    const count = state.racers.length;
    let total = 0;
    for (const racer of state.racers) {
        total += racer.progress;
    }
    const average = averageProgress(total, count);
    const finished = ranking.finishedCount(state);
    const best = ranking.bestProgress(state);
    return { count, total, average, finished, best };
}

function printStats(state) {
    const values = totals(state);
    const top = ranking.leader(state);
    const leaderId = top === null ? "-" : top.rid;
    console.log(
        "STATS racers=" + values.count + " total=" + values.total +
        " avg=" + values.average + " finished=" + values.finished +
        " leader=" + leaderId + " best=" + values.best
    );
}

module.exports = { averageProgress, totals, printStats };
