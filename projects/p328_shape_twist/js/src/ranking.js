"use strict";

const mutations = require("./mutations");

function countFits(engine, cells) {
  let fits = 0;
  let firstX = -1;
  let firstY = -1;
  for (let y = 0; y < engine.h; y += 1) {
    for (let x = 0; x < engine.w; x += 1) {
      if (mutations.placementError(engine, cells, x, y) === null) {
        fits += 1;
        if (firstX < 0) {
          firstX = x;
          firstY = y;
        }
      }
    }
  }
  return { fits, x: firstX, y: firstY };
}

function rankCandidates(engine, limit) {
  const rows = [];
  for (let index = 0; index < engine.order.length; index += 1) {
    const piece = engine.pieces.get(engine.order[index]);
    if (piece.placed) {
      continue;
    }
    const scan = countFits(engine, piece.cells);
    rows.push({
      id: piece.id,
      kind: piece.kind,
      fits: scan.fits,
      x: scan.x,
      y: scan.y,
    });
  }
  rows.sort((left, right) => {
    if (left.fits !== right.fits) {
      return right.fits - left.fits;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  let shown = limit;
  if (shown > rows.length) {
    shown = rows.length;
  }
  return { rows: rows.slice(0, shown), candidates: rows.length };
}

module.exports = { countFits, rankCandidates };
