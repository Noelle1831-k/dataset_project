"use strict";

const MAX_SERIES = 100;
const MAX_POINTS = 2000;

class Store {
  constructor() {
    this.series = new Map();
  }
}

function emptyStore() {
  return new Store();
}

function createSeries(store, id, label) {
  if (store.series.has(id) || store.series.size >= MAX_SERIES) {
    return false;
  }
  store.series.set(id, { id: id, label: label, points: new Map() });
  return true;
}

function getSeries(store, id) {
  return store.series.get(id);
}

function putPoint(store, id, x, y) {
  const series = getSeries(store, id);
  if (series === undefined) {
    return "ID";
  }
  if (!series.points.has(x) && series.points.size >= MAX_POINTS) {
    return "FULL";
  }
  series.points.set(x, y);
  return "OK";
}

function dropPoint(store, id, x) {
  const series = getSeries(store, id);
  if (series === undefined) {
    return "ID";
  }
  if (!series.points.has(x)) {
    return "EMPTY";
  }
  series.points.delete(x);
  return "OK";
}

function sortedPoints(series) {
  const keys = Array.from(series.points.keys());
  keys.sort((a, b) => a - b);
  return keys.map((x) => ({ x: x, y: series.points.get(x) }));
}

function seriesCount(series) {
  return series.points.size;
}

function listSeries(store) {
  const ids = Array.from(store.series.keys());
  ids.sort();
  return ids.map((id) => store.series.get(id));
}

function cloneStore(store) {
  const copy = new Store();
  for (const [id, series] of store.series.entries()) {
    const points = new Map();
    for (const [x, y] of series.points.entries()) {
      points.set(x, y);
    }
    copy.series.set(id, { id: id, label: series.label, points: points });
  }
  return copy;
}

module.exports = {
  MAX_SERIES, MAX_POINTS, Store, emptyStore, createSeries, getSeries,
  putPoint, dropPoint, sortedPoints, seriesCount, listSeries, cloneStore,
};
