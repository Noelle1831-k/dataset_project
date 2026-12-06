"use strict";

const { isIntToken, parseIntStrict, validMetric, metricValue } = require("./parser");

const MAX_K = 100;

function topk(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const metric = args[0];
  if (!validMetric(metric)) {
    return ["ERR BAD_METRIC"];
  }
  if (!isIntToken(args[1])) {
    return ["ERR BAD_VALUE"];
  }
  const k = parseIntStrict(args[1]);
  if (k === null) {
    return ["ERR BAD_VALUE"];
  }
  if (k < 1 || k > MAX_K) {
    return ["ERR LIMIT"];
  }
  const ranked = [];
  for (const body of store.bodies.values()) {
    ranked.push({ value: metricValue(body, metric), bid: body.bid });
  }
  ranked.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    if (left.bid < right.bid) {
      return -1;
    }
    if (left.bid > right.bid) {
      return 1;
    }
    return 0;
  });
  const emitted = k < ranked.length ? k : ranked.length;
  const lines = [];
  let index = 0;
  while (index < emitted) {
    const entry = ranked[index];
    lines.push(String(index + 1) + " " + entry.bid + " " + String(entry.value));
    index += 1;
  }
  lines.push("END " + String(emitted));
  return lines;
}

module.exports = { topk };
