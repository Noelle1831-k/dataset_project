"use strict";

const { formatHex } = require("./parser");
const { renderPalette } = require("./mutations");

function paletteQuery(store, pid) {
  const record = store.get(pid);
  if (record === null) {
    return ["ERR MISSING"];
  }
  if (record.palette === null) {
    return ["ERR NOPALETTE"];
  }
  return renderPalette(record);
}

function distanceSq(a, b) {
  const dr = a[0] - b[0];
  const dg = a[1] - b[1];
  const db = a[2] - b[2];
  return dr * dr + dg * dg + db * db;
}

function matchQuery(store, pid, target) {
  const record = store.get(pid);
  if (record === null) {
    return ["ERR MISSING"];
  }
  if (record.palette === null) {
    return ["ERR NOPALETTE"];
  }
  let best = null;
  let bestDist = 0;
  for (const entry of record.palette) {
    const color = [entry[0], entry[1], entry[2]];
    const dist = distanceSq(color, target);
    if (best === null) {
      best = color;
      bestDist = dist;
      continue;
    }
    if (dist < bestDist) {
      best = color;
      bestDist = dist;
      continue;
    }
    if (dist === bestDist && formatHex(color) < formatHex(best)) {
      best = color;
      bestDist = dist;
    }
  }
  return ["MATCH " + formatHex(best) + " " + String(bestDist)];
}

function countColorsWithPalette(store) {
  let total = 0;
  for (const record of store.allPhotos()) {
    if (record.palette !== null) {
      total += record.palette.length;
    }
  }
  return total;
}

module.exports = { paletteQuery, distanceSq, matchQuery, countColorsWithPalette };
