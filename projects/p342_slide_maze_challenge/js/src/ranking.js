"use strict";

function status_label(level) {
    return level.status === "SOLVED" ? "SOLVED" : "PLAYING";
}

function rank_compare(left, right) {
    const leftSolved = left.status === "SOLVED" ? 0 : 1;
    const rightSolved = right.status === "SOLVED" ? 0 : 1;
    if (leftSolved !== rightSolved) {
        return leftSolved - rightSolved;
    }
    if (left.score !== right.score) {
        return right.score - left.score;
    }
    if (left.moves !== right.moves) {
        return left.moves - right.moves;
    }
    if (left.id < right.id) {
        return -1;
    }
    return left.id > right.id ? 1 : 0;
}

function ordered_levels(store) {
    return store.levels.slice().sort(rank_compare);
}

function rank_lines(store, topK) {
    if (topK <= 0) {
        return [];
    }
    const ordered = ordered_levels(store);
    const count = Math.min(topK, ordered.length);
    const lines = [];
    for (let index = 0; index < count; index += 1) {
        const level = ordered[index];
        lines.push(
            `RANK ${index + 1} ${level.id} ${status_label(level)} ${level.score} ${level.moves}`
        );
    }
    return lines;
}

module.exports = { status_label, ordered_levels, rank_lines };
