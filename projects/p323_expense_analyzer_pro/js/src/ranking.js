"use strict";

// Deterministic category ranking with explicit tie-breaking.

const { parseCount } = require("./parser");
const { spendByCategory } = require("./query");

const RANK_LIMIT = 50;

function rankedCategories(store) {
  const ranked = Array.from(spendByCategory(store).entries());
  ranked.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    if (left[0] > right[0]) {
      return 1;
    }
    return 0;
  });
  return ranked;
}

function cmdRank(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  const limit = parseCount(args[0], 1, RANK_LIMIT);
  if (limit === null) {
    return ["ERR K"];
  }
  const ranked = rankedCategories(store);
  let take = limit;
  if (take > ranked.length) {
    take = ranked.length;
  }
  const lines = ["RANK " + String(take)];
  let index = 0;
  while (index < take) {
    const cat = ranked[index][0];
    const total = ranked[index][1];
    lines.push("R " + String(index + 1) + " " + cat + " " + String(total));
    index += 1;
  }
  return lines;
}

module.exports = { RANK_LIMIT, rankedCategories, cmdRank };
