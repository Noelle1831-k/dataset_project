"use strict";

const { parseRank } = require("./parser");

function compareAssets(left, right) {
    const byScore = right.score() - left.score();
    if (byScore !== 0) {
        return byScore;
    }
    return left.id - right.id;
}

function rankAssets(store, args) {
    const [parsed, error] = parseRank(args);
    if (error !== null) {
        return [error];
    }
    const selected = [];
    for (const asset of store.assets.values()) {
        if (parsed.kind === "all" || asset.kind === parsed.kind) {
            selected.push(asset);
        }
    }
    selected.sort(compareAssets);
    const shown = selected.slice(0, parsed.limit);
    const lines = ["OK " + shown.length];
    for (let i = 0; i < shown.length; i += 1) {
        lines.push("RANK " + (i + 1) + " " + shown[i].id + " " +
            shown[i].score());
    }
    return lines;
}

module.exports = { compareAssets, rankAssets };
