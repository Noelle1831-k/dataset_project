"use strict";

const analytics = require("./analytics");
const parser = require("./parser");

function rankEntries(app, k) {
  const entries = [];
  for (const layer of app.layers) {
    const area = analytics.netArea(app, layer);
    const score = Math.floor((area * layer.opacity) / 10000);
    entries.push({ layer, area, score });
  }
  entries.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.layer.opacity !== b.layer.opacity) {
      return b.layer.opacity - a.layer.opacity;
    }
    return a.layer.id - b.layer.id;
  });
  if (k < entries.length) {
    return entries.slice(0, k);
  }
  return entries;
}

function handleRank(app, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (!app.active) {
    return ["ERR STATE"];
  }
  const k = parser.parseInteger(toks[1]);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (k < 1) {
    return ["ERR RANGE"];
  }
  if (app.layers.length === 0) {
    return ["ERR EMPTY"];
  }
  const lines = [];
  const entries = rankEntries(app, k);
  for (let pos = 0; pos < entries.length; pos += 1) {
    const entry = entries[pos];
    lines.push(`RANK ${pos + 1} ${entry.layer.id} ${entry.score} ${entry.area}`);
  }
  return lines;
}

module.exports = { rankEntries, handleRank };
