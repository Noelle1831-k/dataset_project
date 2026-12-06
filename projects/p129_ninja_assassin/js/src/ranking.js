"use strict";

const { aliveTargets, targetValue } = require("./store");
const { compareIds } = require("./query");

function rankCompare(mission, a, b) {
  const va = targetValue(mission, a);
  const vb = targetValue(mission, b);
  if (va !== vb) {
    return vb - va;
  }
  if (a.pos !== b.pos) {
    return a.pos - b.pos;
  }
  return compareIds(a.tid, b.tid);
}

function ranked(mission, limit) {
  const ordered = aliveTargets(mission)
    .slice()
    .sort((a, b) => rankCompare(mission, a, b));
  if (limit < ordered.length) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function rankLines(mission, limit) {
  const rows = ranked(mission, limit);
  const out = [`count=${rows.length}`];
  let slot = 0;
  while (slot < rows.length) {
    const t = rows[slot];
    out.push(`R ${slot + 1} ${t.tid} ${targetValue(mission, t)}`);
    slot += 1;
  }
  return out;
}

function bestTarget(mission) {
  const rows = ranked(mission, 1);
  if (rows.length === 0) {
    return null;
  }
  return rows[0];
}

function rankSummary(mission) {
  const best = bestTarget(mission);
  if (best === null) {
    return `OK BEST none remain=${aliveTargets(mission).length}`;
  }
  return `OK BEST id=${best.tid} value=${targetValue(mission, best)} remain=${aliveTargets(mission).length}`;
}

module.exports = {
  rankCompare,
  ranked,
  rankLines,
  bestTarget,
  rankSummary,
};
