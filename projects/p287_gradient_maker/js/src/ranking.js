"use strict";

const parser = require("./parser");
const query = require("./query");

const TOP_LIMIT = 64;

function metricValue(g, metric) {
  if (metric === "stops") {
    return g.count();
  }
  if (metric === "span") {
    return g.span();
  }
  if (metric === "alpha") {
    return g.opacity;
  }
  return g.meanLum();
}

function rankRows(store, flt, metric) {
  const rows = [];
  const ids = query.candidates(store, flt);
  for (let i = 0; i < ids.length; i += 1) {
    const g = store.get(ids[i]);
    rows.push({ val: metricValue(g, metric), id: ids[i] });
  }
  rows.sort((a, b) => {
    if (b.val !== a.val) {
      return b.val - a.val;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function handleTop(store, args) {
  if (args.length < 2 || args.length > 3) {
    return ["ERR ARG"];
  }
  const k = parser.asInt(args[0]);
  if (!parser.inRange(k, 1, TOP_LIMIT)) {
    return ["ERR RANGE"];
  }
  const metric = parser.pick(args[1], parser.METRICS);
  if (metric === null) {
    return ["ERR METRIC"];
  }
  let flt = "all";
  if (args.length === 3) {
    flt = parser.pick(args[2], parser.FILTERS);
    if (flt === null) {
      return ["ERR FILTER"];
    }
  }
  const rows = rankRows(store, flt, metric);
  const kept = rows.slice(0, k);
  const lines = ["TOP " + kept.length];
  for (let i = 0; i < kept.length; i += 1) {
    lines.push((i + 1) + " " + kept[i].id + " " + kept[i].val);
  }
  return lines;
}

module.exports = { TOP_LIMIT, metricValue, rankRows, handleTop };
