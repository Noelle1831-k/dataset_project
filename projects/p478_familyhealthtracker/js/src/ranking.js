"use strict";

const query = require("./query");
const data = require("./store");

function rankKey(kind, mid, value) {
    return kind === "H" ? [-value, mid] : [value, mid];
}

function compareRank(kind, left, right) {
    const a = rankKey(kind, left[0], left[1]);
    const b = rankKey(kind, right[0], right[1]);
    if (a[0] !== b[0]) {
        return a[0] - b[0];
    }
    return data.compareText(a[1], b[1]);
}

function rankedCandidates(st, kind) {
    const items = query.metricCandidates(st, kind);
    items.sort((a, b) => compareRank(kind, a, b));
    return items;
}

function topReport(st, kind, limit) {
    const items = rankedCandidates(st, kind);
    const count = Math.min(limit, items.length);
    const lines = ["TOP " + kind + " " + String(count)];
    let pos = 0;
    while (pos < count) {
        const item = items[pos];
        lines.push("RANK " + String(pos + 1) + " " + item[0] + " " + String(item[1]));
        pos += 1;
    }
    return lines;
}

module.exports = { rankKey, rankedCandidates, topReport };
