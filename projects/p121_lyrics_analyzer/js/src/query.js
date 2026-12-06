"use strict";

const { parseNonneg } = require("./parser");
const { sentiment } = require("./analytics");

function selectRange(store, low, high) {
  const picked = [];
  for (const sid of store.ids()) {
    const song = store.get(sid);
    const words = song.words();
    if (words >= low && words <= high) {
      picked.push(song);
    }
  }
  picked.sort((left, right) => {
    if (left.words() !== right.words()) {
      return right.words() - left.words();
    }
    if (left.sid < right.sid) {
      return -1;
    }
    return left.sid > right.sid ? 1 : 0;
  });
  return picked;
}

function doList(store, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const low = parseNonneg(args[0]);
  const high = parseNonneg(args[1]);
  if (low === null || high === null) {
    return ["ERR NUM"];
  }
  if (low > high) {
    return ["ERR RANGE"];
  }
  const rows = [];
  for (const song of selectRange(store, low, high)) {
    rows.push("LIST " + song.sid + " " + song.words() + " " + sentiment(song));
  }
  if (rows.length === 0) {
    return ["LIST EMPTY"];
  }
  return rows;
}

module.exports = { selectRange, doList };
