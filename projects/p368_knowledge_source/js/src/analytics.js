"use strict";

const { lowerAscii, validText } = require("./parser");

function gather(store, category) {
  const chosen = [];
  for (const item of store.allItems()) {
    if (category === null || lowerAscii(item.category) === lowerAscii(category)) {
      chosen.push(item);
    }
  }
  return chosen;
}

function summarize(store, category) {
  const chosen = gather(store, category);
  const count = chosen.length;
  if (count === 0) {
    return "STATS 0 0 0 0 0 0 0 0";
  }
  let total = 0;
  let bookmarks = 0;
  let highlights = 0;
  let notes = 0;
  let minimumYear = chosen[0].year;
  let maximumYear = chosen[0].year;
  const ratings = [];
  for (const item of chosen) {
    total += item.rating;
    ratings.push(item.rating);
    if (item.bookmark !== 0) {
      bookmarks += 1;
    }
    if (item.highlight !== 0) {
      highlights += 1;
    }
    notes += item.notes.length;
    if (item.year < minimumYear) {
      minimumYear = item.year;
    }
    if (item.year > maximumYear) {
      maximumYear = item.year;
    }
  }
  ratings.sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  let median = 0;
  if (count % 2 === 1) {
    median = ratings[middle];
  } else {
    median = Math.floor((ratings[middle - 1] + ratings[middle]) / 2);
  }
  const average = Math.floor(total / count);
  return "STATS " + count + " " + average + " " + median + " " + bookmarks +
    " " + highlights + " " + notes + " " + minimumYear + " " + maximumYear;
}

function runStats(store, args) {
  if (args.length > 1) {
    return ["ERR ARG"];
  }
  let category = null;
  if (args.length === 1) {
    category = args[0];
    if (!validText(category, 24)) {
      return ["ERR ARG"];
    }
  }
  return [summarize(store, category)];
}

module.exports = { gather, summarize, runStats };
