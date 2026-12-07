"use strict";

const { parseInteger } = require("./parser");
const { coveredTotal, tileAreas } = require("./query");

function compareRows(left, right) {
    if (left.area !== right.area) {
        return right.area - left.area;
    }
    if (left.focus !== right.focus) {
        return right.focus - left.focus;
    }
    if (left.tid < right.tid) {
        return -1;
    }
    if (left.tid > right.tid) {
        return 1;
    }
    return 0;
}

function buildRanking(canvas, limit) {
    const areas = tileAreas(canvas);
    const total = coveredTotal(canvas);
    const rows = [];
    for (let slot = 1; slot <= canvas.tiles.length; slot += 1) {
        const tile = canvas.tiles[slot - 1];
        const area = areas.get(slot) || 0;
        if (area <= 0) {
            continue;
        }
        const share = total > 0 ? Math.floor((10000 * area) / total) : 0;
        rows.push({ tid: tile.tid, area, focus: tile.focus, share });
    }
    rows.sort(compareRows);
    return rows.slice(0, limit);
}

function commandRank(state, args) {
    if (!state.hasCanvas()) {
        return ["ERR NO_CANVAS"];
    }
    if (args.length !== 1) {
        return ["ERR SYNTAX"];
    }
    const parsed = parseInteger(args[0], 1, 512);
    if (parsed.error !== null) {
        return ["ERR " + parsed.error];
    }
    const rows = buildRanking(state.canvas, parsed.value);
    const output = ["OK RANK " + rows.length];
    let index = 1;
    for (const row of rows) {
        output.push("R" + index + " " + row.tid + " " + row.area + " " + row.focus + " " + row.share);
        index += 1;
    }
    return output;
}

module.exports = { buildRanking, commandRank };
