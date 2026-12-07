"use strict";

const { colorHistogram, coveredTotal, usedTileCount } = require("./query");

function summarize(canvas) {
    const cells = canvas.width * canvas.height;
    const covered = coveredTotal(canvas);
    const coverageBp = cells > 0 ? Math.floor((10000 * covered) / cells) : 0;
    const histogram = colorHistogram(canvas);
    let totalColor = 0;
    for (const entry of histogram.entries()) {
        totalColor += entry[0] * entry[1];
    }
    const meanColor = covered > 0 ? Math.floor(totalColor / covered) : 0;
    const orderedColors = [];
    const sortedColors = Array.from(histogram.keys()).sort((a, b) => a - b);
    for (const color of sortedColors) {
        const count = histogram.get(color);
        for (let index = 0; index < count; index += 1) {
            orderedColors.push(color);
        }
    }
    const medianColor = covered > 0 ? orderedColors[Math.floor((covered - 1) / 2)] : 0;
    let dominantColor = 0;
    let dominantCount = -1;
    for (const color of sortedColors) {
        const count = histogram.get(color);
        if (count > dominantCount) {
            dominantCount = count;
            dominantColor = color;
        }
    }
    return {
        cells,
        covered,
        coverageBp,
        tiles: usedTileCount(canvas),
        meanColor,
        medianColor,
        dominantColor,
        style: canvas.style,
    };
}

function commandStats(state, args) {
    if (!state.hasCanvas()) {
        return ["ERR NO_CANVAS"];
    }
    if (args.length !== 0) {
        return ["ERR SYNTAX"];
    }
    const data = summarize(state.canvas);
    return ["OK STATS cells=" + data.cells + " covered=" + data.covered +
        " coverage_bp=" + data.coverageBp + " tiles=" + data.tiles +
        " mean_color=" + data.meanColor + " median_color=" + data.medianColor +
        " dominant_color=" + data.dominantColor + " style=" + data.style];
}

module.exports = { summarize, commandStats };
