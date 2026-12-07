"use strict";

const { parseQuery } = require("./parser");

function assetLine(asset) {
    return "ASSET " + asset.id + " " + asset.kind + " " + asset.name +
        " " + asset.palette + " " + asset.complexity + " " +
        asset.layer + " " + asset.score();
}

function matches(asset, kind, low, high) {
    if (kind !== "all" && asset.kind !== kind) {
        return false;
    }
    if (asset.complexity < low) {
        return false;
    }
    if (asset.layer > high) {
        return false;
    }
    return true;
}

function orderedMatches(store, kind, low, high) {
    const selected = [];
    for (const asset of store.assets.values()) {
        if (matches(asset, kind, low, high)) {
            selected.push(asset);
        }
    }
    selected.sort((left, right) => {
        const byScore = right.score() - left.score();
        if (byScore !== 0) {
            return byScore;
        }
        return left.id - right.id;
    });
    return selected;
}

function queryAssets(store, args) {
    const [parsed, error] = parseQuery(args);
    if (error !== null) {
        return [error];
    }
    const selected = orderedMatches(store, parsed.kind, parsed.low, parsed.high);
    const lines = ["OK " + selected.length];
    for (const asset of selected) {
        lines.push(assetLine(asset));
    }
    return lines;
}

module.exports = { assetLine, matches, orderedMatches, queryAssets };
