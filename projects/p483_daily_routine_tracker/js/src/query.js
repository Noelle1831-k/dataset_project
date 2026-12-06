"use strict";

const { AppError, needArgs } = require("./parser");

function listLines(store) {
  if (store.size() === 0) {
    return ["LIST EMPTY"];
  }
  const records = store.sortedById();
  records.sort((left, right) => {
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    if (left.duration !== right.duration) {
      return left.duration - right.duration;
    }
    return left.rid < right.rid ? -1 : left.rid > right.rid ? 1 : 0;
  });
  const lines = [];
  for (const item of records) {
    lines.push(
      "ITEM " + item.rid + " " + item.name + " " + item.duration + " " + item.priority +
      " " + item.energy + " " + item.ok + " " + item.skip + " " + item.streak
    );
  }
  return lines;
}

function search(store, argv) {
  needArgs(argv, 1);
  const needle = argv[0];
  if (needle.length > 32) {
    throw new AppError("ERR ARGS");
  }
  const hits = [];
  for (const item of store.sortedById()) {
    if (item.name.indexOf(needle) !== -1) {
      hits.push(item.rid);
    }
  }
  if (hits.length === 0) {
    return "SEARCH 0";
  }
  return "SEARCH " + hits.length + " " + hits.join(" ");
}

module.exports = { listLines, search };
