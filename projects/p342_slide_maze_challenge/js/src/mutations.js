"use strict";

const history = require("./history");

function find_delta(direction) {
    if (direction === "U") {
        return { dx: 0, dy: -1 };
    }
    if (direction === "D") {
        return { dx: 0, dy: 1 };
    }
    if (direction === "L") {
        return { dx: -1, dy: 0 };
    }
    return { dx: 1, dy: 0 };
}

function apply_move(level, direction, steps) {
    history.push_history(level);
    level.moves += 1;
    const delta = find_delta(direction);
    for (let tick = 0; tick < steps; tick += 1) {
        const nx = level.px + delta.dx;
        const ny = level.py + delta.dy;
        if (nx < 0 || ny < 0 || nx >= level.cols || ny >= level.rows) {
            break;
        }
        if (level.grid[ny][nx] === "#") {
            break;
        }
        const cell = level.grid[ny][nx];
        level.grid[level.py][level.px] = ".";
        level.px = nx;
        level.py = ny;
        if (cell === "*") {
            level.stars += 1;
            level.score += 10;
        } else if (cell === "T") {
            level.traps += 1;
            level.score -= 5;
        } else if (cell === "E") {
            level.status = "SOLVED";
            level.score += 20;
        }
        level.grid[ny][nx] = "P";
        if (cell === "T" || cell === "E") {
            break;
        }
    }
    return level;
}

module.exports = { apply_move };
