"use strict";

const { MAX_SERIES, MAX_POINTS } = require("./store");

function createSeries(store, ident, name, values) {
  if (store.find(ident) !== undefined) {
    return "DUPLICATE";
  }
  if (store.items.size >= MAX_SERIES) {
    return "LIMIT";
  }
  store.create(ident, name, values);
  return null;
}

function setValue(store, ident, pos, value) {
  const series = store.find(ident);
  if (series === undefined) {
    return { error: "NOT_FOUND", info: null };
  }
  if (pos < 0 || pos > series.length()) {
    return { error: "RANGE", info: null };
  }
  if (pos === series.length() && series.length() >= MAX_POINTS) {
    return { error: "LIMIT", info: null };
  }
  const oldLen = series.length();
  let oldValue = 0;
  if (pos === oldLen) {
    series.values.push(value);
  } else {
    oldValue = series.values[pos];
    series.values[pos] = value;
  }
  return { error: null, info: { pos, oldValue, oldLen } };
}

function deleteSeries(store, ident) {
  const series = store.find(ident);
  if (series === undefined) {
    return { error: "NOT_FOUND", series: null };
  }
  return { error: null, series: store.detach(ident) };
}

module.exports = { createSeries, setValue, deleteSeries };
