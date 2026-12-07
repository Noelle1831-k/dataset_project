"use strict";

function count_cells(level, wanted) {
    let total = 0;
    for (const row of level.grid) {
        for (const ch of row) {
            if (ch === wanted) {
                total += 1;
            }
        }
    }
    return total;
}

function state_line(level) {
    const starsLeft = count_cells(level, "*");
    const trapsLeft = count_cells(level, "T");
    return [
        "STATE",
        level.id,
        level.status,
        String(level.moves),
        String(level.score),
        String(level.stars),
        String(level.traps),
        String(level.px),
        String(level.py),
        String(starsLeft),
        String(trapsLeft),
    ].join(" ");
}

module.exports = { count_cells, state_line };
