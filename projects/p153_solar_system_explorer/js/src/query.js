"use strict";

const { validKind, validId, validMetric, isIntToken, parseIntStrict, metricValue } = require("./parser");
const analytics = require("./analytics");

function listBodies(store, args) {
  let selected;
  if (args.length === 0) {
    selected = store.sortedBodies();
  } else if (args.length === 2 && args[0] === "KIND") {
    if (!validKind(args[1])) {
      return ["ERR BAD_KIND"];
    }
    selected = store.sortedBodies().filter((body) => body.kind === args[1]);
  } else if (args.length === 2 && args[0] === "PARENT") {
    if (!validId(args[1])) {
      return ["ERR BAD_ID"];
    }
    selected = store.sortedBodies().filter((body) => body.parent === args[1]);
  } else {
    return ["ERR SYNTAX"];
  }
  const lines = selected.map((body) => body.row());
  lines.push("COUNT " + String(selected.length));
  return lines;
}

function window(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const metric = args[0];
  if (!validMetric(metric)) {
    return ["ERR BAD_METRIC"];
  }
  if (!isIntToken(args[1]) || !isIntToken(args[2])) {
    return ["ERR BAD_VALUE"];
  }
  const lo = parseIntStrict(args[1]);
  const hi = parseIntStrict(args[2]);
  if (lo === null || hi === null) {
    return ["ERR BAD_VALUE"];
  }
  if (lo > hi) {
    return ["ERR BAD_RANGE"];
  }
  const pairs = [];
  for (const body of store.bodies.values()) {
    const value = metricValue(body, metric);
    if (value < lo || value > hi) {
      continue;
    }
    pairs.push({ value: value, bid: body.bid });
  }
  pairs.sort((left, right) => {
    if (left.value !== right.value) {
      return left.value - right.value;
    }
    if (left.bid < right.bid) {
      return -1;
    }
    if (left.bid > right.bid) {
      return 1;
    }
    return 0;
  });
  const lines = pairs.map((pair) => pair.bid + " " + String(pair.value));
  const values = pairs.map((pair) => pair.value);
  lines.push(analytics.aggregateLine(values));
  return lines;
}

module.exports = { listBodies, window };
