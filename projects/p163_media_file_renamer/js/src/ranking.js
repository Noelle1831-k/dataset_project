"use strict";

const pr = require("./parser");

const KEYS = ["size", "dur", "date", "name"];

function compareFor(key) {
  return function (left, right) {
    let diff = 0;
    if (key === "name") {
      diff = pr.compareText(left.name, right.name);
    } else if (key === "date") {
      diff = left.date - right.date;
    } else {
      diff = right[key] - left[key];
    }
    if (diff !== 0) {
      return diff;
    }
    return pr.compareText(left.id, right.id);
  };
}

function ordered(store, key) {
  return store.sortedItems().sort(compareFor(key));
}

function rank(store, args) {
  pr.arity(args, 2);
  const want = pr.parseInteger(args[0]);
  if (want === null) {
    throw new pr.CmdError("ARG");
  }
  if (want < 1 || want > 100) {
    throw new pr.CmdError("RANGE");
  }
  const key = args[1];
  if (KEYS.indexOf(key) < 0) {
    throw new pr.CmdError("KEY");
  }
  const pool = ordered(store, key);
  const take = want < pool.length ? want : pool.length;
  const lines = ["OK RANK " + take];
  for (let pos = 0; pos < take; pos++) {
    const rec = pool[pos];
    lines.push("R " + (pos + 1) + " " + rec.id + " " + rec.name + " " + rec[key]);
  }
  return lines;
}

module.exports = { KEYS, compareFor, ordered, rank };
