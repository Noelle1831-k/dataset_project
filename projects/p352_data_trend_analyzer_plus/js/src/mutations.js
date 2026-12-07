"use strict";

const {
  MAX_POINTS, MAX_SERIES, createSeries, getSeries, putPoint, dropPoint,
} = require("./store");

function applyCreate(store, history, id, label) {
  if (getSeries(store, id) !== undefined) {
    return "EXISTS";
  }
  if (store.series.size >= MAX_SERIES) {
    return "FULL";
  }
  history.record(store, "CREATE");
  createSeries(store, id, label);
  return "OK";
}

function applyAdd(store, history, id, x, y) {
  const series = getSeries(store, id);
  if (series === undefined) {
    return "ID";
  }
  if (!series.points.has(x) && series.points.size >= MAX_POINTS) {
    return "FULL";
  }
  history.record(store, "ADD");
  putPoint(store, id, x, y);
  return "OK";
}

function applyDel(store, history, id, x) {
  const series = getSeries(store, id);
  if (series === undefined) {
    return "ID";
  }
  if (!series.points.has(x)) {
    return "EMPTY";
  }
  history.record(store, "DEL");
  dropPoint(store, id, x);
  return "OK";
}

module.exports = { applyCreate, applyAdd, applyDel };
