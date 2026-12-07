"use strict";
const { parseBound } = require("./lexer");
const { mediumOk, MIN_SCORE, MAX_SCORE, itemLine } = require("./domain");

function filterItems(registry, args) {
  if (args.length !== 3) {
    return ["ERR BAD_ARG"];
  }
  const [medium, culture, token] = args;
  const threshold = parseBound(token, MIN_SCORE, MAX_SCORE);
  if (threshold === undefined || (medium !== "*" && !mediumOk(medium))) {
    return ["ERR BAD_ARG"];
  }
  const found = registry.allItems().filter((item) =>
    (medium === "*" || item.medium === medium) &&
    (culture === "*" || item.culture === culture) && item.score >= threshold);
  if (found.length === 0) {
    return ["EMPTY"];
  }
  found.sort((left, right) => right.score - left.score || left.id.localeCompare(right.id));
  return found.map(itemLine);
}

function leaderboard(registry, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARG"];
  }
  const limit = parseBound(args[0], 1, 100);
  if (limit === undefined) {
    return ["ERR BAD_ARG"];
  }
  const ranked = registry.allItems();
  if (ranked.length === 0) {
    return ["EMPTY"];
  }
  ranked.sort((left, right) => right.score - left.score ||
    left.year - right.year || left.id.localeCompare(right.id));
  const lines = [];
  const take = Math.min(limit, ranked.length);
  for (let index = 0; index < take; index += 1) {
    const item = ranked[index];
    lines.push("RANK " + (index + 1) + "|" + item.id + "|" + item.score);
  }
  return lines;
}

module.exports = { filterItems, leaderboard };
