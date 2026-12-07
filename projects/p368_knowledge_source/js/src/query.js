"use strict";

const { containsText, inRange, lowerAscii, parseInteger, validText } = require("./parser");

function relevance(item, needle) {
  let score = 0;
  const title = lowerAscii(item.title);
  if (title === needle) {
    score += 80;
  }
  if (title.includes(needle)) {
    score += 40;
  }
  if (lowerAscii(item.category).includes(needle)) {
    score += 15;
  }
  for (const note of item.notes) {
    if (lowerAscii(note).includes(needle)) {
      score += 10;
    }
  }
  return score;
}

function comparePairs(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.item.rating !== right.item.rating) {
    return right.item.rating - left.item.rating;
  }
  if (left.item.year !== right.item.year) {
    return right.item.year - left.item.year;
  }
  if (left.item.ident < right.item.ident) {
    return -1;
  }
  return left.item.ident > right.item.ident ? 1 : 0;
}

function searchPairs(store, keyword, category, minimum) {
  const needle = lowerAscii(keyword);
  const pairs = [];
  for (const item of store.allItems()) {
    if (category !== null && lowerAscii(item.category) !== lowerAscii(category)) {
      continue;
    }
    if (minimum !== null && item.rating < minimum) {
      continue;
    }
    const score = relevance(item, needle);
    if (score > 0) {
      pairs.push({ item, score });
    }
  }
  pairs.sort(comparePairs);
  return pairs;
}

function runSearch(store, args) {
  if (args.length < 1 || args.length > 3) {
    return ["ERR ARG"];
  }
  const keyword = args[0];
  if (!validText(keyword, 48)) {
    return ["ERR ARG"];
  }
  let category = null;
  let minimum = null;
  if (args.length >= 2) {
    category = args[1];
    if (!validText(category, 24)) {
      return ["ERR ARG"];
    }
  }
  if (args.length === 3) {
    minimum = parseInteger(args[2]);
    if (minimum === null) {
      return ["ERR ARG"];
    }
    if (!inRange(minimum, 0, 100)) {
      return ["ERR RANGE"];
    }
  }
  const pairs = searchPairs(store, keyword, category, minimum);
  const lines = ["RESULT " + pairs.length];
  for (const pair of pairs) {
    const item = pair.item;
    lines.push(
      "HIT " + item.ident + " " + pair.score + " " + item.rating + " " +
      item.year + " " + item.bookmark + " " + item.highlight + " " +
      item.notes.length + " " + item.title + " " + item.category
    );
  }
  return lines;
}

module.exports = { relevance, searchPairs, runSearch };
