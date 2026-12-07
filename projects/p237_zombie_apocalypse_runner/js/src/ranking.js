"use strict";

const { ParseError, parseInteger, requireTokens } = require("./parser");

function rankCompare(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.hp !== b.hp) {
    return b.hp - a.hp;
  }
  if (a.sid < b.sid) {
    return -1;
  }
  if (a.sid > b.sid) {
    return 1;
  }
  return 0;
}

function selectTop(world, k) {
  const ordered = world.survivors.slice().sort(rankCompare);
  const limit = k > ordered.length ? ordered.length : k;
  return ordered.slice(0, limit);
}

function cmdRank(world, tokens) {
  requireTokens(tokens, 2);
  const k = parseInteger(tokens[1]);
  if (k <= 0) {
    throw new ParseError("ARG");
  }
  const rows = selectTop(world, k);
  const lines = ["RANK " + rows.length];
  for (let pos = 0; pos < rows.length; pos += 1) {
    const s = rows[pos];
    lines.push("R " + (pos + 1) + " " + s.sid + " " + s.score + " " +
      s.hp + " " + s.zone);
  }
  return lines.join("\n");
}

module.exports = { rankCompare, selectTop, cmdRank };
