"use strict";

const parser = require("./parser");

function runThrough(st, r, c, tile, dr, dc) {
  let total = 1;
  let nr = r + dr;
  let nc = c + dc;
  while (st.inRange(nr, nc) && st.cell(nr, nc) === tile) {
    total += 1;
    nr += dr;
    nc += dc;
  }
  nr = r - dr;
  nc = c - dc;
  while (st.inRange(nr, nc) && st.cell(nr, nc) === tile) {
    total += 1;
    nr -= dr;
    nc -= dc;
  }
  return total;
}

function placeGain(st, r, c, tile, value) {
  let gain = value;
  for (let d = 0; d < parser.DIRS.length; d += 1) {
    const nr = r + parser.DIRS[d][0];
    const nc = c + parser.DIRS[d][1];
    if (!st.inRange(nr, nc)) {
      continue;
    }
    const other = st.cell(nr, nc);
    if (other === ".") {
      continue;
    }
    if (other === tile) {
      gain += 2;
    } else {
      gain += 1;
    }
  }
  const horizontal = runThrough(st, r, c, tile, 0, 1);
  if (horizontal >= 3) {
    gain += 3 * horizontal;
  }
  const vertical = runThrough(st, r, c, tile, 1, 0);
  if (vertical >= 3) {
    gain += 3 * vertical;
  }
  return gain;
}

function truncDiv(num, den) {
  if (den === 0) {
    return 0;
  }
  if (num < 0) {
    return -Math.floor(-num / den);
  }
  return Math.floor(num / den);
}

function cmdStats(st, args) {
  if (args.length !== 0) {
    return "ERR BAD_ARGS";
  }
  if (st.nPlayers === 0) {
    return "ERR NO_INIT";
  }
  const mean = truncDiv(st.scoreSum(), st.nPlayers);
  return "STATS " + String(st.totalTiles()) + " " + String(st.played) + " "
    + String(st.undone) + " " + String(st.bestScore()) + " " + String(mean);
}

module.exports = { runThrough, placeGain, truncDiv, cmdStats };
