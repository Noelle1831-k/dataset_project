"use strict";

function* coveredCells(canvas) {
    for (let row = 0; row < canvas.height; row += 1) {
        for (let col = 0; col < canvas.width; col += 1) {
            const owner = canvas.owners[row][col];
            if (owner !== 0) {
                yield [row, col, canvas.colors[row][col], owner];
            }
        }
    }
}

function coveredTotal(canvas) {
    let total = 0;
    for (let row = 0; row < canvas.height; row += 1) {
        for (let col = 0; col < canvas.width; col += 1) {
            if (canvas.owners[row][col] !== 0) {
                total += 1;
            }
        }
    }
    return total;
}

function colorHistogram(canvas) {
    const histogram = new Map();
    for (const cell of coveredCells(canvas)) {
        const color = cell[2];
        histogram.set(color, (histogram.get(color) || 0) + 1);
    }
    return histogram;
}

function tileAreas(canvas) {
    const areas = new Map();
    for (const cell of coveredCells(canvas)) {
        const owner = cell[3];
        areas.set(owner, (areas.get(owner) || 0) + 1);
    }
    return areas;
}

function usedTileCount(canvas) {
    return tileAreas(canvas).size;
}

module.exports = { coveredCells, coveredTotal, colorHistogram, tileAreas, usedTileCount };
