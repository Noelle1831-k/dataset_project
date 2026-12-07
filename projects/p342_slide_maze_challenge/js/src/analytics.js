"use strict";

const ranking = require("./ranking");

function trunc_div(value, divisor) {
    if (divisor <= 0) {
        return 0;
    }
    const magnitude = Math.floor(Math.abs(value) / divisor);
    return value >= 0 ? magnitude : -magnitude;
}

function stats_line(store) {
    let solved = 0;
    let stars = 0;
    let traps = 0;
    let scoreSum = 0;
    let movesSum = 0;
    for (const level of store.levels) {
        if (level.status === "SOLVED") {
            solved += 1;
        }
        stars += level.stars;
        traps += level.traps;
        scoreSum += level.score;
        movesSum += level.moves;
    }
    const total = store.levels.length;
    const best = total > 0 ? ranking.ordered_levels(store)[0].id : "-";
    return (
        `STATS levels=${total} solved=${solved} playing=${total - solved} ` +
        `stars=${stars} traps=${traps} score_sum=${scoreSum} ` +
        `moves_sum=${movesSum} avg_score=${trunc_div(scoreSum, total)} ` +
        `avg_moves=${trunc_div(movesSum, total)} best=${best}`
    );
}

module.exports = { trunc_div, stats_line };
