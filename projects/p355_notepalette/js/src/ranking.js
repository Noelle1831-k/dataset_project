"use strict";

const { paletteStats, scoreOf } = require("./analytics");
const { arity, parseUint } = require("./parser");

function rankedRows(store, limit) {
  const entries = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const pal = store.palettes[ids[i]];
    const stats = paletteStats(pal.colors);
    const score = scoreOf(stats);
    entries.push({ score: score, count: stats.n, pid: ids[i] });
  }
  entries.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.count !== b.count) {
      return b.count - a.count;
    }
    return a.pid - b.pid;
  });
  const lines = [];
  let pos = 1;
  for (let i = 0; i < entries.length; i += 1) {
    if (pos > limit) {
      break;
    }
    const row = entries[i];
    lines.push("R " + pos + " " + row.pid + " " + row.score + " " + row.count);
    pos += 1;
  }
  return lines;
}

function handle(store, toks) {
  if (!arity(toks, 1, 1)) {
    return ["ERR ARGS"];
  }
  const limit = parseUint(toks[1], 1, 999999);
  if (limit === null) {
    return ["ERR ARGS"];
  }
  if (store.count() === 0) {
    return ["NONE"];
  }
  return rankedRows(store, limit);
}

module.exports = { rankedRows, handle };
