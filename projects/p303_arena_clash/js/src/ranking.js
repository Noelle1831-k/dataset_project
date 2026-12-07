"use strict";

const lex = require("./parser");

function compareUnits(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.elims !== right.elims) {
    return right.elims - left.elims;
  }
  return left.id - right.id;
}

function doRank(st, toks) {
  if (toks.length !== 2) {
    return [lex.err("ARGS")];
  }
  const limit = lex.parseInteger(toks[1], 1, 64);
  if (!limit.ok) {
    return [lex.err("RANGE")];
  }
  const ranked = st.fighters.filter((unit) => unit.score > 0);
  ranked.sort(compareUnits);
  const shown = ranked.slice(0, limit.value);
  const lines = ["RANK " + shown.length];
  let pos = 1;
  for (const unit of shown) {
    lines.push("R " + pos + " " + unit.id + " " + unit.team + " " + unit.score + " " + unit.elims);
    pos += 1;
  }
  return lines;
}

module.exports = { compareUnits, doRank };
