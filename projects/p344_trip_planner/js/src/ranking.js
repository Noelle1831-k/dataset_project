"use strict";

const { parseRange, isMode } = require("./parser");
const { edgeWeight } = require("./query");

function rankRoutes(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const count = parseRange(tokens[1], 1, 200);
  const mode = tokens[2];
  if (count === null || !isMode(mode)) {
    return ["ERR ARG"];
  }
  const scored = [];
  for (const route of store.sortedRoutes()) {
    scored.push({ score: edgeWeight(route, mode), rid: route.rid });
  }
  scored.sort((left, right) => {
    if (left.score !== right.score) {
      return left.score - right.score;
    }
    return left.rid - right.rid;
  });
  const chosen = scored.slice(0, count);
  const lines = ["RANK " + chosen.length];
  let position = 1;
  for (const row of chosen) {
    lines.push("S " + position + " " + row.rid + " " + row.score);
    position += 1;
  }
  return lines;
}

module.exports = { rankRoutes };
