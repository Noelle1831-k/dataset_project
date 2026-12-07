"use strict";

function colorScore(stop) {
    const weighted = 299 * stop.r + 587 * stop.g + 114 * stop.b;
    return Math.floor((weighted * (stop.a + 1)) / 256);
}

function rankedStops(store) {
    const rows = [];
    for (const item of store.items) {
        rows.push({ score: colorScore(item), pos: item.pos, sid: item.sid, stop: item });
    }
    rows.sort((left, right) => {
        if (left.score !== right.score) {
            return right.score - left.score;
        }
        if (left.pos !== right.pos) {
            return left.pos - right.pos;
        }
        return left.sid < right.sid ? -1 : left.sid > right.sid ? 1 : 0;
    });
    return rows;
}

function topStop(store) {
    const rows = rankedStops(store);
    if (rows.length === 0) {
        return null;
    }
    return rows[0].stop;
}

function formatTop(store, count) {
    if (count < 1 || count > 50) {
        return ["ERR RANGE"];
    }
    const rows = rankedStops(store);
    const size = Math.min(count, rows.length);
    const lines = ["OK TOP " + size];
    for (let index = 0; index < size; index += 1) {
        const row = rows[index];
        lines.push("RANK " + (index + 1) + " " + row.sid + " " + row.score);
    }
    return lines;
}

module.exports = { colorScore, rankedStops, topStop, formatTop };
