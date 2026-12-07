"use strict";

const { parseIntToken } = require("./parser");
const { reachableStars } = require("./query");

const MAX_NEAREST = 200;

function rankStars(game) {
  const items = reachableStars(game);
  items.sort((left, right) => {
    if (left[0] !== right[0]) {
      return left[0] - right[0];
    }
    if (left[1] !== right[1]) {
      return left[1] - right[1];
    }
    return left[2] - right[2];
  });
  return items;
}

function nearestItems(game, limit) {
  const ranked = rankStars(game);
  if (limit >= ranked.length) {
    return ranked;
  }
  return ranked.slice(0, limit);
}

function formatNearest(items) {
  const parts = ["NEAREST", String(items.length)];
  for (const item of items) {
    parts.push(String(item[0]));
    parts.push(String(item[1]));
    parts.push(String(item[2]));
  }
  return parts.join(" ");
}

function cmdNearest(game, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const limit = parseIntToken(args[0]);
  if (limit === null) {
    return "ERR ARGS";
  }
  if (limit < 1 || limit > MAX_NEAREST) {
    return "ERR RANGE";
  }
  return formatNearest(nearestItems(game, limit));
}

module.exports = { rankStars, nearestItems, formatNearest, cmdNearest, MAX_NEAREST };
