"use strict";

const { inRange, lowerAscii, parseInteger, validText } = require("./parser");

function itemScore(item) {
  const notes = item.notes.length;
  return item.rating * 100 + item.year + item.bookmark * 30 + item.highlight * 20 + notes * 10;
}

function orderedItems(store, category) {
  const selected = [];
  for (const item of store.allItems()) {
    if (category !== null && lowerAscii(item.category) !== lowerAscii(category)) {
      continue;
    }
    selected.push(item);
  }
  selected.sort((left, right) => {
    const scoreGap = itemScore(right) - itemScore(left);
    if (scoreGap !== 0) {
      return scoreGap;
    }
    if (left.rating !== right.rating) {
      return right.rating - left.rating;
    }
    if (left.year !== right.year) {
      return right.year - left.year;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    return left.ident > right.ident ? 1 : 0;
  });
  return selected;
}

function runRank(store, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR ARG"];
  }
  const limit = parseInteger(args[0]);
  if (limit === null) {
    return ["ERR ARG"];
  }
  if (!inRange(limit, 1, 100)) {
    return ["ERR RANGE"];
  }
  let category = null;
  if (args.length === 2) {
    category = args[1];
    if (!validText(category, 24)) {
      return ["ERR ARG"];
    }
  }
  const ordered = orderedItems(store, category);
  const count = Math.min(limit, ordered.length);
  const lines = ["RANK " + count];
  for (let position = 0; position < count; position += 1) {
    const item = ordered[position];
    lines.push(
      "ENTRY " + (position + 1) + " " + item.ident + " " + itemScore(item) +
      " " + item.rating + " " + item.year
    );
  }
  return lines;
}

module.exports = { itemScore, orderedItems, runRank };
