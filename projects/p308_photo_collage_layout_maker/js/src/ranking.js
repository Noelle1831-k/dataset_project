"use strict";

const P = require("./parser");

function areaOf(item) {
  return item.w * item.h;
}

function compareRank(a, b) {
  const diff = areaOf(b) - areaOf(a);
  if (diff !== 0) {
    return diff;
  }
  if (a.id < b.id) {
    return -1;
  }
  return a.id > b.id ? 1 : 0;
}

function topItems(state, k) {
  const ranked = state.items.slice().sort(compareRank);
  return k >= ranked.length ? ranked : ranked.slice(0, k);
}

function handle(state, tokens) {
  if (!P.argcIs(tokens, [2])) {
    return ["ERR E_SYNTAX"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  const k = P.toInt(tokens[1]);
  if (k === null) {
    return ["ERR E_ARG"];
  }
  if (!P.inRange(k, 1, 64)) {
    return ["ERR E_ARG"];
  }
  const rows = topItems(state, k);
  const lines = ["TOP " + rows.length];
  for (const it of rows) {
    lines.push(it.id + " " + areaOf(it));
  }
  return lines;
}

function sortedAreas(state) {
  return state.items.map(areaOf).sort((a, b) => a - b);
}

function medianArea(areas) {
  const n = areas.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return areas[mid];
  }
  return Math.floor((areas[mid - 1] + areas[mid]) / 2);
}

function maxArea(state) {
  let best = 0;
  for (const it of state.items) {
    const val = areaOf(it);
    if (val > best) {
      best = val;
    }
  }
  return best;
}

module.exports = { areaOf, compareRank, topItems, handle, sortedAreas, medianArea, maxArea };
