"use strict";

const { getSeries, listSeries, sortedPoints } = require("./store");

function lowerBound(points, target) {
  let left = 0;
  let right = points.length;
  while (left < right) {
    const mid = left + Math.floor((right - left) / 2);
    if (points[mid].x < target) {
      left = mid + 1;
    } else {
      right = mid;
    }
  }
  return left;
}

function selectRange(series, low, high) {
  const points = sortedPoints(series);
  const left = lowerBound(points, low);
  const right = lowerBound(points, high + 1);
  return points.slice(left, right);
}

function queryRange(store, id, low, high) {
  const series = getSeries(store, id);
  if (series === undefined) {
    return null;
  }
  return selectRange(series, low, high);
}

function queryList(store) {
  return listSeries(store);
}

module.exports = { lowerBound, selectRange, queryRange, queryList };
