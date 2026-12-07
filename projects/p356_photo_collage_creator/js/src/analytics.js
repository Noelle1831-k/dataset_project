"use strict";

const { footprint, tileArea } = require("./store");

function intersectionArea(first, second) {
  const [leftA, topA, rightA, bottomA] = footprint(first);
  const [leftB, topB, rightB, bottomB] = footprint(second);
  const left = Math.max(leftA, leftB);
  const right = Math.min(rightA, rightB);
  const top = Math.max(topA, topB);
  const bottom = Math.min(bottomA, bottomB);
  if (right <= left || bottom <= top) {
    return 0;
  }
  return (right - left) * (bottom - top);
}

function overlapTotal(tiles) {
  let total = 0;
  for (let index = 0; index < tiles.length; index += 1) {
    for (let cursor = index + 1; cursor < tiles.length; cursor += 1) {
      total += intersectionArea(tiles[index], tiles[cursor]);
    }
  }
  return total;
}

function boundingBox(tiles) {
  if (tiles.length === 0) {
    return [0, 0, 0, 0];
  }
  let minX = 1000000;
  let minY = 1000000;
  let maxX = 0;
  let maxY = 0;
  for (const tile of tiles) {
    const [left, top, right, bottom] = footprint(tile);
    minX = Math.min(minX, left);
    minY = Math.min(minY, top);
    maxX = Math.max(maxX, right);
    maxY = Math.max(maxY, bottom);
  }
  return [minX, minY, maxX, maxY];
}

function medianArea(areas) {
  if (areas.length === 0) {
    return 0;
  }
  const ordered = areas.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function stats(store) {
  const tiles = store.allTiles();
  const areas = tiles.map((tile) => tileArea(tile));
  const count = tiles.length;
  let total = 0;
  for (const area of areas) {
    total += area;
  }
  const canvasArea = store.width * store.height;
  let coverage = 0;
  if (canvasArea > 0) {
    coverage = Math.floor(total * 10000 / canvasArea);
  }
  const overlap = overlapTotal(tiles);
  const [minX, minY, maxX, maxY] = boundingBox(tiles);
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = medianArea(areas);
  const fields = [
    count, total, canvasArea, coverage, overlap,
    minX, minY, maxX, maxY, mean, median,
  ];
  return `STATS ${fields.join(" ")}`;
}

module.exports = { intersectionArea, overlapTotal, boundingBox, medianArea, stats };
