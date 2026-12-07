"use strict";

const { centroidOf, squaredDistance } = require("./domain");

function sortedKeys(model) {
  return Object.keys(model).sort();
}

function nearestCentroid(model, x, y) {
  let bestLabel = null;
  let bestDistance = 0;
  for (const label of sortedKeys(model)) {
    const centroid = model[label];
    const distance = squaredDistance(x, y, centroid.x, centroid.y);
    if (bestLabel === null || distance < bestDistance) {
      bestLabel = label;
      bestDistance = distance;
    }
  }
  return { label: bestLabel, distance: bestDistance };
}

function filterByLabel(samples, label) {
  return samples.filter((item) => item.label === label);
}

function scanSpread(samples, label, centroid) {
  let total = 0;
  let count = 0;
  for (const item of samples) {
    if (item.label !== label) {
      continue;
    }
    total += squaredDistance(item.x, item.y, centroid.x, centroid.y);
    count += 1;
  }
  return { total, count };
}

function rankClasses(samples, model, limit, minCount) {
  const rows = [];
  for (const label of sortedKeys(model)) {
    const members = filterByLabel(samples, label);
    if (members.length < minCount) {
      continue;
    }
    const spread = scanSpread(samples, label, model[label]).total;
    rows.push({
      label,
      count: members.length,
      cx: model[label].x,
      cy: model[label].y,
      spread,
    });
  }
  rows.sort((left, right) => {
    if (left.count !== right.count) {
      return right.count - left.count;
    }
    return left.label < right.label ? -1 : left.label > right.label ? 1 : 0;
  });
  return rows.slice(0, limit);
}

function rebuildModel(samples) {
  const grouped = Object.create(null);
  for (const item of samples) {
    if (grouped[item.label] === undefined) {
      grouped[item.label] = [];
    }
    grouped[item.label].push(item);
  }
  const model = Object.create(null);
  for (const label of Object.keys(grouped).sort()) {
    model[label] = centroidOf(grouped[label]);
  }
  return model;
}

module.exports = {
  sortedKeys,
  nearestCentroid,
  filterByLabel,
  scanSpread,
  rankClasses,
  rebuildModel,
};
