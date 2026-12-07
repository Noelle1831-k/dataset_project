"use strict";

const store = require("./store");

function scanRect(engine, x1, y1, x2, y2) {
  let targets = 0;
  let covered = 0;
  let free = 0;
  let y = y1;
  while (y <= y2) {
    let x = x1;
    while (x <= x2) {
      if (store.isTarget(engine, x, y)) {
        targets += 1;
        if (engine.occupied[y][x] !== null) {
          covered += 1;
        }
      } else if (engine.occupied[y][x] === null) {
        free += 1;
      }
      x += 1;
    }
    y += 1;
  }
  const gaps = targets - covered;
  let covBp = 0;
  if (targets > 0) {
    covBp = Math.floor(covered * 10000 / targets);
  }
  return { targets, covered, gaps, free, covBp };
}

module.exports = { scanRect };
