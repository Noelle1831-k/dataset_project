"use strict";

const { FILTERS, parseIdentifier, parseRule } = require("./parser");

function matches(level, filt) {
  if (filt === "ALL") {
    return true;
  }
  if (filt === "SOLVED") {
    return level.solved;
  }
  if (filt === "UNSOLVED") {
    return !level.solved;
  }
  return level.gen === filt;
}

function showLevel(store, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const lid = parseIdentifier(toks[1]);
  if (lid === null) {
    return ["ERR SYNTAX"];
  }
  const level = store.get(lid);
  if (level === null) {
    return ["ERR NO_LEVEL"];
  }
  const status = level.solved ? "SOLVED" : "OPEN";
  const head = "LEVEL " + lid + " " + level.gen + " " + level.op + " " + level.n +
    " " + status + " " + level.attempts + " " + level.hints + " " + level.score;
  const body = "SEQ " + level.seq.join(" ");
  return [head, body];
}

function listLevels(store, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const filt = parseRule(toks[1], FILTERS);
  if (filt === null) {
    return ["ERR BAD_FILTER"];
  }
  const picked = [];
  for (const level of store.ordered()) {
    if (matches(level, filt)) {
      picked.push(level);
    }
  }
  const lines = ["LIST " + filt + " " + picked.length];
  for (const level of picked) {
    const status = level.solved ? "SOLVED" : "OPEN";
    lines.push("LEVEL " + level.id + " " + level.gen + " " + level.op + " " + status + " " + level.score);
  }
  return lines;
}

module.exports = { matches, showLevel, listLevels };
