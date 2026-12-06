"use strict";

const analytics = require("./analytics");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function buildBins(colors) {
  const buckets = Object.create(null);
  for (let i = 0; i < colors.length; i += 1) {
    const value = colors[i];
    const key = query.binId(value);
    const bucket = buckets[key];
    if (bucket === undefined) {
      buckets[key] = [1, query.red(value), query.green(value), query.blue(value)];
    } else {
      bucket[0] += 1;
      bucket[1] += query.red(value);
      bucket[2] += query.green(value);
      bucket[3] += query.blue(value);
    }
  }
  return buckets;
}

function rankRows(colors, limit) {
  const buckets = buildBins(colors);
  const rows = [];
  const keys = Object.keys(buckets);
  for (let i = 0; i < keys.length; i += 1) {
    const bucket = buckets[keys[i]];
    const count = bucket[0];
    const key = Number(keys[i]);
    rows.push({
      count: count,
      key: key,
      red: Math.floor(bucket[1] / count),
      green: Math.floor(bucket[2] / count),
      blue: Math.floor(bucket[3] / count),
    });
  }
  rows.sort((left, right) => {
    if (left.count !== right.count) {
      return right.count - left.count;
    }
    return left.key - right.key;
  });
  if (rows.length > limit) {
    return rows.slice(0, limit);
  }
  return rows;
}

function cmdPalette(state, args, invert) {
  const verb = invert ? "COMP" : "PALETTE";
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const ident = parser.parseId(args[0]);
  if (ident === null) {
    return ["ERR ARG"];
  }
  const image = store.findImage(state, ident);
  if (image === null) {
    return ["ERR ID"];
  }
  const limit = parser.parseScalar(args[1], 1, 32);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const colors = query.iterColors(image);
  const rows = rankRows(colors, limit);
  return analytics.renderPalette(verb, ident, rows, invert);
}

module.exports = {
  buildBins,
  rankRows,
  cmdPalette,
};
