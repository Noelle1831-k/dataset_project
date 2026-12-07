"use strict";

const ranking = require("./ranking");

function integerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function statsLines(store) {
  const items = store.all();
  let total = 0;
  const sizes = [];
  for (const item of items) {
    total += item.size;
    sizes.push(item.size);
  }
  sizes.sort((a, b) => a - b);
  const count = sizes.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = integerMedian(sizes);
  const values = {};
  for (const kind of ["content", "name", "size"]) {
    const groups = ranking.groupDuplicates(items, kind);
    let wasted = 0;
    for (const group of groups) {
      wasted += group.wasted;
    }
    values[kind] = [groups.length, wasted];
  }
  const lines = [
    "FILES " + count,
    "TOTAL " + total,
    "MEAN " + mean,
    "MEDIAN " + median,
    "GROUPS content=" + values.content[0] + " name=" + values.name[0] + " size=" + values.size[0],
    "WASTED content=" + values.content[1] + " name=" + values.name[1] + " size=" + values.size[1],
  ];
  return lines;
}

module.exports = { integerMedian, statsLines };
