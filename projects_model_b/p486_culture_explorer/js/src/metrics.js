"use strict";

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function report(registry) {
  const items = registry.allItems();
  const count = items.length;
  if (count === 0) {
    return "REPORT count=0 avg=0 median=0 cultures=0";
  }
  let total = 0;
  for (const item of items) {
    total += item.score;
  }
  const scores = items.map((item) => item.score).sort((a, b) => a - b);
  return "REPORT count=" + count + " avg=" + Math.floor(total / count) +
    " median=" + median(scores) + " cultures=" + registry.cultureCount();
}

function inspect(registry, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARG";
  }
  const item = registry.get(args[0]);
  if (item === undefined) {
    return "ERR NOT_FOUND";
  }
  return [item.id, item.title, item.medium, item.culture, item.year, item.score]
    .reduce((line, value, index) => line + (index === 0 ? "ITEM " : "|") + value, "");
}

module.exports = { median, report, inspect };
