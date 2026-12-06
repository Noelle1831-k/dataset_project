"use strict";

const parser = require("./parser");

function compareRank(a, b) {
  if (a.severity !== b.severity) {
    return b.severity - a.severity;
  }
  if (a.duration !== b.duration) {
    return b.duration - a.duration;
  }
  return a.id - b.id;
}

function rankConditions(store, history, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return { ok: false, lines: ["ERR ARGS"] };
  }
  const k = parser.parseStrictInt(tokens[1], 1, 1000);
  if (k === null) {
    return { ok: false, lines: ["ERR RANGE"] };
  }
  let mode = "ALL";
  if (tokens.length === 3) {
    mode = parser.parseFilter(tokens[2]);
    if (mode === null) {
      return { ok: false, lines: ["ERR FILTER"] };
    }
  }
  const rows = store.selected(mode);
  rows.sort(compareRank);
  const lines = [];
  let emitted = 0;
  for (let i = 0; i < rows.length; i += 1) {
    if (emitted >= k) {
      break;
    }
    emitted += 1;
    const cond = rows[i];
    lines.push([
      emitted,
      cond.id,
      cond.name,
      cond.severity,
      cond.duration
    ].join(" "));
  }
  lines.push("COUNT " + emitted);
  return { ok: true, lines };
}

function bestCondition(rows) {
  let best = null;
  for (let i = 0; i < rows.length; i += 1) {
    const cond = rows[i];
    if (best === null) {
      best = cond;
      continue;
    }
    if (compareRank(cond, best) < 0) {
      best = cond;
    }
  }
  return best;
}

module.exports = { rankConditions, compareRank, bestCondition };
