"use strict";

const { parseNonneg, validId } = require("./parser");
const { sentiment, topWords, wordCounts } = require("./analytics");

function uniquenessBp(song) {
  const words = song.words();
  if (words === 0) {
    return 0;
  }
  return Math.floor((wordCounts(song).size * 10000) / words);
}

function doTop(store, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const sid = args[0];
  if (!validId(sid)) {
    return ["ERR ID"];
  }
  const song = store.get(sid);
  if (song === null) {
    return ["ERR NOTFOUND"];
  }
  const count = parseNonneg(args[1]);
  if (count === null || count < 1) {
    return ["ERR NUM"];
  }
  const rows = [];
  let position = 1;
  for (const pair of topWords(song, count)) {
    rows.push("TOP " + position + " " + pair[0] + " " + pair[1]);
    position += 1;
  }
  return rows;
}

function rankEntries(store) {
  const entries = [];
  for (const sid of store.ids()) {
    const song = store.get(sid);
    entries.push([sid, sentiment(song), uniquenessBp(song)]);
  }
  entries.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    if (left[2] !== right[2]) {
      return right[2] - left[2];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    return left[0] > right[0] ? 1 : 0;
  });
  return entries;
}

function doRank(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const count = parseNonneg(args[0]);
  if (count === null || count < 1) {
    return ["ERR NUM"];
  }
  let entries = rankEntries(store);
  if (count < entries.length) {
    entries = entries.slice(0, count);
  }
  const rows = [];
  let position = 1;
  for (const entry of entries) {
    rows.push("RANK " + position + " " + entry[0] + " " + entry[1] + " " + entry[2]);
    position += 1;
  }
  return rows;
}

module.exports = { uniquenessBp, doTop, rankEntries, doRank };
