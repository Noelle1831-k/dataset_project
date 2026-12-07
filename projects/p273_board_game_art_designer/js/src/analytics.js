"use strict";

const { compareAssets } = require("./ranking");

function medianValue(values) {
    if (values.length === 0) {
        return 0;
    }
    const ordered = values.slice().sort((left, right) => left - right);
    const middle = Math.floor(ordered.length / 2);
    if (ordered.length % 2 === 1) {
        return ordered[middle];
    }
    return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function bestAsset(assets) {
    if (assets.length === 0) {
        return null;
    }
    return assets.slice().sort(compareAssets)[0];
}

function statsCommand(store, args) {
    if (args.length !== 0) {
        return ["ERR SYNTAX"];
    }
    const assets = Array.from(store.assets.values());
    const count = assets.length;
    if (count === 0) {
        return ["STATS 0 0 0 0 0 0 0 0"];
    }
    let complexitySum = 0;
    let scoreSum = 0;
    let layerSum = 0;
    const palettes = new Set();
    for (const asset of assets) {
        complexitySum += asset.complexity;
        scoreSum += asset.score();
        layerSum += asset.layer;
        palettes.add(asset.palette);
    }
    const meanBp = Math.floor(complexitySum * 10000 / count);
    const median = medianValue(assets.map((asset) => asset.complexity));
    const best = bestAsset(assets);
    const layerBp = Math.floor(layerSum * 10000 / count);
    const line = "STATS " + count + " " + complexitySum + " " + meanBp +
        " " + median + " " + scoreSum + " " + best.id + " " +
        palettes.size + " " + layerBp;
    return [line];
}

module.exports = { medianValue, bestAsset, statsCommand };
