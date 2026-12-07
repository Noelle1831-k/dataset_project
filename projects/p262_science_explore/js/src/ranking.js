"use strict";

const parser = require("./parser");

function rank(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const [fieldText, limitText] = args;
  let only = -1;
  if (fieldText !== "ALL") {
    only = parser.fieldIndex(fieldText);
    if (only < 0) {
      return ["ERR FIELD"];
    }
  }
  const limit = parser.parseBounded(limitText, 1, 100);
  if (limit === null) {
    return ["ERR RANGE"];
  }
  const chosen = [];
  for (const item of store.items.values()) {
    if (only >= 0 && item.field !== only) {
      continue;
    }
    chosen.push(item);
  }
  chosen.sort((left, right) => {
    const leftScore = left.quality * 100 - left.cost;
    const rightScore = right.quality * 100 - right.cost;
    if (leftScore !== rightScore) {
      return rightScore - leftScore;
    }
    if (left.cost !== right.cost) {
      return left.cost - right.cost;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  const shown = chosen.slice(0, limit);
  const lines = ["RANK " + shown.length];
  for (let i = 0; i < shown.length; i += 1) {
    const item = shown[i];
    lines.push("TOP " + (i + 1) + " " + item.id + " " +
      (item.quality * 100 - item.cost));
  }
  lines.push("END");
  return lines;
}

module.exports = { rank };
