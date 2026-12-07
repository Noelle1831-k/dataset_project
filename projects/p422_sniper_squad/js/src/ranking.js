"use strict";

// Deterministic ranking: score descending, identifier ascending.

const parser = require("./parser");

const MAX_RANK = 200;

function orderByScore(targets) {
  return targets.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.id - right.id;
  });
}

function topK(targets, k) {
  const ordered = orderByScore(targets);
  const limited = [];
  let idx = 0;
  while (idx < ordered.length && idx < k) {
    limited.push(ordered[idx]);
    idx += 1;
  }
  return limited;
}

function cmdRank(game, toks) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (toks.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const k = parser.parseIntStrict(toks[1]);
  if (!parser.inRange(k, 1, MAX_RANK)) {
    return ["ERR RANGE"];
  }
  const rows = topK(game.targets, k);
  const out = ["RANK " + rows.length];
  let pos = 1;
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    out.push(pos + " " + row.id + " " + row.name + " " + row.score);
    pos += 1;
  }
  return out;
}

module.exports = { MAX_RANK, orderByScore, topK, cmdRank };
