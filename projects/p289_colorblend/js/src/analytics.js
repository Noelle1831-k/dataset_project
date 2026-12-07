"use strict";

const { topStop } = require("./ranking");

function computeStats(store) {
    const count = store.items.length;
    if (count === 0) {
        return [0, 0, 0, 0, 0, 0, 0, "-"];
    }
    let totalPos = 0;
    let totalR = 0;
    let totalG = 0;
    let totalB = 0;
    let totalA = 0;
    let low = store.items[0].pos;
    let high = low;
    for (const item of store.items) {
        totalPos += item.pos;
        totalR += item.r;
        totalG += item.g;
        totalB += item.b;
        totalA += item.a;
        if (item.pos < low) {
            low = item.pos;
        }
        if (item.pos > high) {
            high = item.pos;
        }
    }
    const brightest = topStop(store).sid;
    return [count, Math.floor(totalPos / count), Math.floor(totalR / count),
        Math.floor(totalG / count), Math.floor(totalB / count),
        Math.floor(totalA / count), high - low, brightest];
}

function formatStats(store) {
    const values = computeStats(store);
    return "STATS " + values.join(" ");
}

module.exports = { computeStats, formatStats };
