"use strict";

const parser = require("./parser");

function query(store, tokens) {
  if (tokens.length !== 3) {
    console.log("ERR SYNTAX");
    return;
  }
  const terrain = parser.terrainId(tokens[1]);
  const minimum = parser.parseNonneg(tokens[2]);
  if (terrain < 0) {
    console.log("ERR TERRAIN");
    return;
  }
  if (minimum === null) {
    console.log("ERR ARG");
    return;
  }
  const matches = [];
  for (const item of store.items) {
    if (terrain !== 5 && item.terrain !== terrain) {
      continue;
    }
    if (item.power < minimum) {
      continue;
    }
    matches.push(item);
  }
  matches.sort((left, right) => left.tid - right.tid);
  console.log("OK QUERY", matches.length);
  for (const item of matches) {
    const score = parser.territoryScore(item.power, item.loyalty, item.terrain);
    console.log("T", item.tid, item.name, parser.terrainName(item.terrain),
      item.power, item.loyalty, score);
  }
}

module.exports = { query };
