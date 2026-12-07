"use strict";

const LIMIT = 100;

function capture(level) {
    return {
        grid: level.grid.map((row) => row.slice()),
        px: level.px,
        py: level.py,
        status: level.status,
        moves: level.moves,
        score: level.score,
        stars: level.stars,
        traps: level.traps,
    };
}

function push_history(level) {
    if (level.history.length >= LIMIT) {
        level.history.shift();
    }
    level.history.push(capture(level));
}

function undo(level) {
    if (level.history.length === 0) {
        return false;
    }
    const saved = level.history.pop();
    level.grid = saved.grid.map((row) => row.slice());
    level.px = saved.px;
    level.py = saved.py;
    level.status = saved.status;
    level.moves = saved.moves;
    level.score = saved.score;
    level.stars = saved.stars;
    level.traps = saved.traps;
    return true;
}

module.exports = { push_history, undo };
